import os
import guidance
from guidance import models, gen, select
from flask import Flask, request, jsonify
from pathlib import Path

os.environ['ANSI_COLORS_DISABLED'] = '1'
os.environ['CLICK_TERMINAL_OUTPUT_ENCODING'] = 'utf-8'

# Inicializamos la aplicacion Flask
app = Flask(__name__)

database = {
    "agent_ids": [],
    "belief_types": [],
    "desire_types": [],
    "intention_types": []
}

# Configurar la conexion fura de la ruta para que solo cargue una vez
print("Iniciando servidor y cargando el modelo en memoria...")

BASE_DIR = Path(__file__).resolve().parent
LLAMA_PATH = os.path.join(BASE_DIR, "Modelos", "Meta-Llama-3.1-8B-Instruct-Q6_K.gguf")
MISTRAL_PATH = os.path.join(BASE_DIR, "Modelos", "Mistral-Nemo-12B-ArliAI-RPMax-v1.1-Q6_K.gguf")

llm = models.LlamaCpp(
    model=LLAMA_PATH, 
    n_gpu_layers=-1,
    n_ctx=2048,
    echo=False
)
print("¡Modelo listo y esperando peticiones!")

# Endpoint para inicializar el servidor con los datos de Unreal
@app.route('/init', methods=['POST'])
def init():
    datos = request.get_json()

    global database
    database["agent_ids"] = datos.get("agent_ids", [])
    database["belief_types"] = datos.get("belief_types", [])
    database["desire_types"] = datos.get("desire_types", [])
    database["intention_types"] = datos.get("intention_types", [])

    print("Modelo inicializado con los datos del mundo")
    print(database)

    return jsonify({"message": "Servidor inicializado y modelo cargado"}), 200

# Endpoint para generar un texti del agente como respuesta al usuario
@app.route('/generar_respuesta', methods=['POST'])
def generar_respuesta():
    # Capturamos el json de la llamada rest
    datos_recibidos = request.get_json()

    # Verificamos que contenga el prompt
    if not datos_recibidos or 'prompt' not in datos_recibidos:
        return jsonify({"error": "Falta el campo 'prompt' en el JSON"}), 400
    
    print("Generando respuesta")

    agent = datos_recibidos["agent"]
    beliefs_texto = datos_recibidos["beliefs"]
    desires_texto = datos_recibidos['desires']
    intentions_texto = datos_recibidos['intentions']
    user_prompt = datos_recibidos['prompt']
        
# Definimos una identidad y contexto más fuertes para el NPC
    prompt = f"""You are an NPC character in a fictional video game. 
You must speak and act according to your character's traits and current state. 
Be concise and stay in character at all times.
- Your ID (name) is: {agent}
Your current mental state (BDI):
- Beliefs (What you know/think): {beliefs_texto}
- Desires (What you want): {desires_texto}
- Intentions (What you are doing): {intentions_texto}
The player approaches you and says: "{user_prompt}"
Based on your BDI state, generate a short and immersive response to the player."""
    
    try:
        # Construir el programa de guidance
        with guidance.user():
            lm = llm + prompt

        with guidance.assistant():
            # Forzamos la estructura json
            lm += gen(name="texto", max_tokens=100, stop=".")

        # Extraer datos y guardar el archivo localmente
        datos_limpios = lm["texto"]

        print(f"--- Respuesta generada ---\n{lm}\n--- Fin de la respuesta ---")

        # Devolver la respuesta a quien hizo la llamada rest
        return jsonify({
            "response": datos_limpios
        }), 200

    except Exception as e:
        return jsonify({"error": str(e)}), 500

@app.route('/evaluar_deseo', methods=['POST'])
def evaluar_deseo():
    datos_recibidos = request.get_json()

    # Ahora requerimos que Unreal nos pase tanto los beliefs como los targets válidos
    if not datos_recibidos or 'beliefs' not in datos_recibidos:
        return jsonify({"error": "Faltan datos"}), 400
        
    print("Evaluando beliefs")
    
    agent = datos_recibidos["agent"]
    beliefs_texto = datos_recibidos['beliefs']

    prompt_bdi = f"""You are an NPC character in a fictional video game. 
You must speak and act according to your character's traits and beliefs, even if they are violent or aggressive.
Your ID (name) is: {agent}. 
Your current beliefs are: {beliefs_texto}. 
CRITICAL JSON RULES:
- "desire-type": The action to perform.
- "who": The ID of the agent that EXECUTES the action. Since you are acting on your own beliefs, this MUST be your ID ({agent}) unless you want someone else to do it.
- "target": The ID of the agent RECEIVING the action.
Based on these beliefs, calculate your most logical desire and target."""

    try:
        with guidance.user():
            lm = llm + prompt_bdi

        with guidance.assistant():
            lm += "{\n"
            lm += '  "desire-type": "' + select(database['desire_types'], name="desire-type") + '",\n'
            lm += '  "who": "' + select(database['agent_ids'], name="who") + '",\n'
            lm += '  "target": "' + select(database['agent_ids'], name="target") + '"\n'
            lm += "}"

        print(f"--- Evaluación del deseo generada ---\n{lm}\n--- Fin de la evaluación ---")

        return jsonify({
            "desire-type": lm["desire-type"],
            "who": lm["who"],
            "target": lm["target"]
        }), 200
        
    except Exception as e:
        return jsonify({"error": str(e)}), 500

# Arrancar el servidor Flask
if __name__ == '__main__':
    # host='0.0.0.0' permite que se conecten otros equipos de la red local
    app.run(host='0.0.0.0', port=5000, debug=False)