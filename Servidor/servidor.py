import os
import guidance
import json
import logging
from datetime import datetime
import time
from llama_cpp import Llama
from guidance import models, gen, select
from flask import Flask, request, jsonify
from pathlib import Path
from colorama import init, Fore

os.environ['ANSI_COLORS_DISABLED'] = '1'
os.environ['CLICK_TERMINAL_OUTPUT_ENCODING'] = 'utf-8'

# Colores
init(autoreset=True)
INFO = Fore.CYAN
EXITO = Fore.GREEN
AVISO = Fore.YELLOW
ERROR = Fore.RED

# Inicializamos la aplicacion Flask
app = Flask(__name__)

# Configuracion del mundo
database = {
    "agent_ids": [],
    "belief_types": [],
    "desire_types": [],
    "intention_types": []
}

print(f"{INFO}[STATUS] Iniciando servidor y cargando el modelo en memoria...")

BASE_DIR = Path(__file__).resolve().parent

# Mistral RP es un modelo entrenado para ser mas creativo, bueno para rpgs guiño guiño, puede ser interesante compararlo con el normal tmb
MISTRAL_ROLEPLAY_PATH = os.path.join(BASE_DIR, "Modelos", "Mistral-Nemo-12B-ArliAI-RPMax-v1.2-Q6_K.gguf")
MISTRAL_PATH = os.path.join(BASE_DIR, "Modelos", "Mistral-Nemo-Instruct-2407-Q6_K.gguf")
# Este es un modelo llama pequeño normal
LLAMA_PATH = os.path.join(BASE_DIR, "Modelos", "Meta-Llama-3.1-8B-Instruct-Q6_K.gguf")
# Modelo grande de gemma por si queremos usarlo (aunque tarda mucho)
GEMMA_PATH = os.path.join(BASE_DIR, "Modelos", "google_gemma-4-31B-it-Q5_K_S.gguf")

MODELO_ACTIVO = LLAMA_PATH

# Cosas de la telemtria
# Se genera el nombre del archivo con la fecha y el nombre del modelo
nombre_modelo = os.path.splitext(os.path.basename(MODELO_ACTIVO))[0]
timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
nombre_archivo = f"{nombre_modelo}_{timestamp}.jsonl"
LOG_FILE = os.path.join(BASE_DIR, nombre_archivo)

# Creamos un logger específico para no interferir con los logs internos de Flask
jsonl_logger = logging.getLogger("JSONL_LOGGER")
jsonl_logger.setLevel(logging.INFO)

# FileHandler asegura que el archivo se abre en modo 'append' de forma segura
file_handler = logging.FileHandler(LOG_FILE, encoding='utf-8')
file_handler.setFormatter(logging.Formatter('%(message)s'))
jsonl_logger.addHandler(file_handler)

# Funcion para registrar cada peticion en el archivo
def registrar_interaccion(endpoint, agente, contexto, resultado):
    registro = {
        "timestamp": time.time() * 1000,
        "endpoint": endpoint,
        "agente": agente,
        "contexto": contexto,
        "resultado": resultado
    }
    
    jsonl_logger.info(json.dumps(registro, ensure_ascii=False))

cpp_model = Llama(
    model_path=MODELO_ACTIVO,
    n_gpu_layers=20,
    n_ctx=2048,
    use_mmap=False,
    verbose=False
)

llm = models.LlamaCpp(model=cpp_model)

""" llm = models.LlamaCpp(
    model=MISTRAL_ROLEPLAY_PATH,
    n_gpu_layers=-1,
    n_ctx=2048,
    n_mmap=False,
    use_mlock=False,
    echo=False
) """

print(f"{EXITO}[STATUS] Modelo listo")

# Endpoint para inicializar el servidor con los datos de Unreal
@app.route('/init', methods=['POST'])
def init():
    datos = request.get_json()

    global database
    database["agent_ids"] = datos.get("agent_ids", [])
    database["belief_types"] = datos.get("belief_types", [])
    database["desire_types"] = datos.get("desire_types", [])
    database["intention_types"] = datos.get("intention_types", [])

    print(f"\n{INFO}[STATUS] Modelo inicializado con los datos del mundo")
    print(database)

    return jsonify({"message": "Servidor inicializado y modelo cargado"}), 200

# Endpoint para generar un texti del agente como respuesta al usuario
@app.route('/generar_respuesta', methods=['POST'])
def generar_respuesta():
    datos_recibidos = request.get_json()

    # Verificamos que contenga el prompt
    if not datos_recibidos or 'prompt' not in datos_recibidos:
        print(f"\n{ERROR}[LLM] Falta el campo prompt en el json de dialogo")
        return jsonify({"error": "Falta el campo 'prompt' en el JSON"}), 400
    
    print(f"\n{INFO}[LLM] Generando respuesta...")

    agent = datos_recibidos["agent"]
    beliefs_texto = datos_recibidos["beliefs"]
    desires_texto = datos_recibidos['desires']
    intentions_texto = datos_recibidos['intentions']
    user_prompt = datos_recibidos['prompt']
        
    # Prompt especificando todo
    prompt = f"""You are an NPC character in a fictional video game. 
You must speak and act according to your character's traits and current state. 
Be concise and stay in character at all times.
- Your ID (name) is: {agent}
Your current mental state (BDI):
Beliefs (What you know/think):\n{beliefs_texto}
Desires (What you want):\n{desires_texto}
Intentions (What you are doing):\n{intentions_texto}
The player approaches you and says: "{user_prompt}"
Based on your BDI state, generate a short and immersive response to the player."""
    
    try:
        # Construir el programa de guidance
        with guidance.user():
            lm = llm + prompt

        # Forzamos la estructura json
        with guidance.assistant():
            lm += gen(name="texto", max_tokens=20, stop=".")

        # Extraer datos y guardar el archivo localmente
        datos_limpios = lm["texto"]

        print(f"{EXITO}[LLM] --- Respuesta generada ---\n{lm}\n[LLM] --- Fin de la respuesta ---")

        registrar_interaccion(
            endpoint="/generar_respuesta",
            agente=agent,
            contexto={
                "user_prompt": user_prompt,
                "beliefs": beliefs_texto,
                "desires": desires_texto,
                "intentions": intentions_texto
            },
            resultado=datos_limpios
        )

        # Devolver la respuesta a quien hizo la llamada rest
        return jsonify({
            "response": datos_limpios
        }), 200

    except Exception as e:
        print(f"\n{ERROR}[LLM] Error generando la respuesta")
        return jsonify({"error": str(e)}), 500

# Endpoint para evaluar los beliefs del agente
@app.route('/evaluar_beliefs', methods=['POST'])
def evaluar_beliefs():
    datos_recibidos = request.get_json()

    # Comproabmos que esten los beliefs
    if not datos_recibidos or 'beliefs' not in datos_recibidos:
        print(f"\n{ERROR}[LLM] Falta el campo beliefs en el json de beliefs")
        return jsonify({"error": "Faltan datos"}), 400
        
    print(f"\n{INFO}[LLM] Evaluando beliefs...")
    
    agent = datos_recibidos["agent"]
    beliefs_texto = datos_recibidos['beliefs']

    # Prompt especificando todo
    prompt = f"""You are an NPC character in a fictional video game. 
You must speak and act according to your character's traits and beliefs, even if they are violent or aggressive.
Your ID (name) is: {agent}. 
Your current beliefs are:\n{beliefs_texto}. 
CRITICAL JSON RULES:
- "desire-type": The action to perform.
- "who": The ID of the agent that EXECUTES the action. Since you are acting on your own beliefs, this MUST be your ID ({agent}) unless you want someone else to do it.
- "target": The ID of the agent RECEIVING the action.
Based on these beliefs, calculate your most logical desire and target."""

    try:
        with guidance.user():
            lm = llm + prompt

        # Estructra json
        with guidance.assistant():
            lm += "{\n"
            lm += '  "desire-type": "' + select(database['desire_types'], name="desire-type") + '",\n'
            lm += '  "who": "' + select(database['agent_ids'], name="who") + '",\n'
            lm += '  "target": "' + select(database['agent_ids'], name="target") + '"\n'
            lm += "}"

        print(f"{EXITO}[LLM] --- Evaluación del deseo generada ---\n{lm}\n[LLM] --- Fin de la evaluación ---")

        resultado_json = {
            "desire-type": lm["desire-type"],
            "who": lm["who"],
            "target": lm["target"]
        }

        registrar_interaccion(
            endpoint="/evaluar_beliefs",
            agente=agent,
            contexto=beliefs_texto,
            resultado=resultado_json
        )

        return jsonify(resultado_json), 200
        
    except Exception as e:
        print(f"\n{ERROR}[LLM] Error generando el deseo")
        return jsonify({"error": str(e)}), 500
    
@app.route('/evaluar_desires', methods=['POST'])
def evaluar_desires():
    datos_recibidos = request.get_json()

    # Comproabmos que esten los beliefs
    if not datos_recibidos or 'desires' not in datos_recibidos:
        print(f"\n{ERROR}[LLM] Falta el campo desires en el json de desires")
        return jsonify({"error": "Faltan datos"}), 400
        
    print(f"\n{INFO}[LLM] Evaluando desires...")
    
    agent = datos_recibidos["agent"]
    desires_texto = datos_recibidos['desires']

    # Prompt especificando todo
    prompt = f"""You are an NPC character in a fictional video game. 
You must speak and act according to your character's traits and desires, even if they are violent or aggressive.
Your ID (name) is: {agent}. 
Your current desires are:\n{desires_texto}. 
CRITICAL JSON RULES:
- "intention-type": The action to perform.
- "who": The ID of the agent that EXECUTES the action. Since you are acting on your own desires, this MUST be your ID ({agent}).
- "target": The ID of the agent RECEIVING the action.
Based on these desires, calculate your most logical intention and target."""

    try:
        with guidance.user():
            lm = llm + prompt

        # Estructra json
        with guidance.assistant():
            lm += "{\n"
            lm += '  "intention-type": "' + select(database['intention_types'], name="intention-type") + '",\n'
            lm += '  "who": "' + select(database['agent_ids'], name="who") + '",\n'
            lm += '  "target": "' + select(database['agent_ids'], name="target") + '"\n'
            lm += "}"

        print(f"{EXITO}[LLM] --- Evaluación de la intencion generada ---\n{lm}\n[LLM] --- Fin de la evaluación ---")

        resultado_json = {
            "intention-type": lm["intention-type"],
            "who": lm["who"],
            "target": lm["target"]
        }

        registrar_interaccion(
            endpoint="/evaluar_desires",
            agente=agent,
            contexto=desires_texto,
            resultado=resultado_json
        )

        return jsonify(resultado_json), 200
        
    except Exception as e:
        print(f"\n{ERROR}[LLM] Error generando la intencion")
        return jsonify({"error": str(e)}), 500

# Arrancar el servidor Flask
if __name__ == '__main__':
    # host='0.0.0.0' permite que se conecten otros equipos de la red local
    app.run(host='0.0.0.0', port=5000, debug=False)