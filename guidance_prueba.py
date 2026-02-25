import os
import guidance
import json
from guidance import models, gen, select

# Servidor FLASK
# Llamada rest

# 1. Configurar la conexión con .llamafile
# Nota: .llamafile actúa como un servidor compatible con OpenAI.
# No necesitamos una API key real, pero la librería suele pedir algún string.
llm = models.LlamaCpp(
    model="C:/Users/javic/Desktop/phi.gguf", 
    n_gpu_layers=-1,
    n_ctx=2048
)

# 2. Definir el objetivo
# Queremos generar un JSON con: nombre, edad, y clase (guerrero/mago/ladrón)
prompt_sistema = "Eres un asistente experto en juegos de rol (RPG)."

# 3. Construir el programa de Guidance
# El operador += va agregando contexto y generación al estado del modelo.
with guidance.user():
    lm = llm + "Genera un perfil de personaje NPC en formato JSON."

with guidance.assistant():
    lm += "Aquí tienes el perfil solicitado: \n"
    
    # Forzamos la estructura JSON carácter por carácter
    lm += "{"
    lm += '"nombre": "' + gen(name="nombre_npc", stop='"') + '", '
    lm += '"edad": ' + gen(regex="[0-9]+", name="edad") + ', '
    
    # Aquí usamos 'select' para forzar una de las opciones específicas
    lm += '"clase": "' + select(["Guerrero", "Mago", "Ladrón"], name="clase") + '"'
    lm += "}"

datos_limpios = {
    "nombre": lm["nombre_npc"],
    "edad": int(lm["edad"]),       # Convertimos a entero real
    "clase": lm["clase"]
}

carpeta_actual = os.path.dirname(os.path.abspath(__file__))

# Une la carpeta con el nombre del archivo (funciona en Windows, Mac y Linux)
ruta_completa = os.path.join(carpeta_actual, "resultado.json")

print(f"--- Intentando guardar en: {ruta_completa} ---")

with open(ruta_completa, "w", encoding="utf-8") as f:
    json.dump(datos_limpios, f, indent=4, ensure_ascii=False)