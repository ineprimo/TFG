import os
import guidance
import json
from guidance import models, gen, select
from flask import Flask, request, jsonify

# Inicializamos la aplicacion Flask
app = Flask(__name__)

# Configurar la conexion fura de la ruta para que solo cargue una vez
print("Iniciando servidor y cargando el modelo en memoria...")
llm = models.LlamaCpp(
    model="C:/Users/javic/Desktop/phi.gguf", 
    n_gpu_layers=-1,
    n_ctx=2048,
    echo=False 
)
print("¡Modelo listo y esperando peticiones!")

# Definir el endpoint rest
@app.route('/generar', methods=['POST'])
def generar_personaje():
    # Capturamos el json de la llamada rest
    datos_recibidos = request.get_json()
    
    # Verificamos que contenga el prompt
    if not datos_recibidos or 'prompt' not in datos_recibidos:
        return jsonify({"error": "Falta el campo 'prompt' en el JSON"}), 400
        
    prompt_usuario = datos_recibidos['prompt']
    
    try:
        # Construir el programa de guidance
        with guidance.user():
            lm = llm + prompt_usuario

        with guidance.assistant():
            # Forzamos la estructura json
            lm += "{\n"
            lm += '  "nombre": "' + gen(name="nombre_npc", stop='"') + '",\n'
            lm += '  "edad": ' + gen(regex="[0-9]+", name="edad") + ',\n'
            lm += '  "clase": "' + select(["Guerrero", "Mago", "Ladrón"], name="clase") + '"\n'
            lm += "}"

        # Extraer datos y guardar el archivo localmente
        datos_limpios = {
            "nombre": lm["nombre_npc"],
            "edad": int(lm["edad"]),
            "clase": lm["clase"]
        }

        carpeta_actual = os.path.dirname(os.path.abspath(__file__))
        ruta_completa = os.path.join(carpeta_actual, "resultado.json")
        
        print(f"--- Guardando resultado de la petición en: {ruta_completa} ---")
        with open(ruta_completa, "w", encoding="utf-8") as f:
            json.dump(datos_limpios, f, indent=4, ensure_ascii=False)

        # Devolver la respuesta a quien hizo la llamada rest
        return jsonify({
            "status": "success",
            "personaje": datos_limpios
        }), 200

    except Exception as e:
        return jsonify({"error": str(e)}), 500

# Arrancar el servidor Flask
if __name__ == '__main__':
    # host='0.0.0.0' permite que se conecten otros equipos de la red local
    app.run(host='0.0.0.0', port=5000, debug=False)