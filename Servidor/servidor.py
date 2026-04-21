import guidance
from guidance import models, gen, select
from flask import Flask, request, jsonify

# Inicializamos la aplicacion Flask
app = Flask(__name__)

database = {
    "agent_ids": [],
    "belief_types": [],
    "desire_types": [],
    "itention_types": []
}

# Configurar la conexion fura de la ruta para que solo cargue una vez
print("Iniciando servidor y cargando el modelo en memoria...")
llm = models.LlamaCpp(
    model="C:/Users/javic/Desktop/phi.gguf", 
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
    database["itention_types"] = datos.get("itention_types", [])

    return jsonify({"message": "Servidor inicializado y modelo cargado"}), 200

# Endpoint para generar un texti del agente como respuesta al usuario
@app.route('/generar_respuesta', methods=['POST'])
def generar_respuesta():
    # Capturamos el json de la llamada rest
    datos_recibidos = request.get_json()

    # Verificamos que contenga el prompt
    if not datos_recibidos or 'prompt' not in datos_recibidos:
        return jsonify({"error": "Falta el campo 'prompt' en el JSON"}), 400
        
    prompt_usuario = f"""Based on the following beliefs, desires and intentions, generate a response to the user prompt.\n\n
                            Beliefs: {database['belief_types']}\n
                            Desires: {database['desire_types']}\n
                            Intentions: {database['itention_types']}\n\n
                            User prompt: {datos_recibidos['prompt']}"""

    print(prompt_usuario)
    
    try:
        # Construir el programa de guidance
        with guidance.user():
            lm = llm + prompt_usuario

        with guidance.assistant():
            # Forzamos la estructura json
            lm += gen(name="texto")

        # Extraer datos y guardar el archivo localmente
        datos_limpios = lm["texto"]

        print(f"--- Respuesta generada ---\n{lm}\n--- Fin de la respuesta ---")

        # Devolver la respuesta a quien hizo la llamada rest
        return jsonify({
            "respuesta": datos_limpios
        }), 200

    except Exception as e:
        return jsonify({"error": str(e)}), 500

@app.route('/evaluar_deseo', methods=['POST'])
def evaluar_deseo():
    datos_recibidos = request.get_json()

    # Ahora requerimos que Unreal nos pase tanto los beliefs como los targets válidos
    if not datos_recibidos or 'beliefs' not in datos_recibidos:
        return jsonify({"error": "Faltan datos"}), 400
        
    beliefs_texto = datos_recibidos['beliefs']
    
    prompt_bdi = f"You are an AI agent. Your current beliefs are: {beliefs_texto}. Based on these beliefs, what is your desire and target agent?"

    print(prompt_bdi)

    try:
        with guidance.user():
            lm = llm + prompt_bdi

        with guidance.assistant():
            lm += "{\n"
            lm += '  "desire-type": "' + select(database['desire_types'], name="desire-type") + '",\n'
            lm += '  "who": "' + select(database['agent_ids'], name="who") + '"\n'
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