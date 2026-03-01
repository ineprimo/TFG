import requests

# URL
url = "http://127.0.0.1:5000/generar"

# Prompt
payload = {
    "prompt": "Genera un personaje NPC que sea un viejo veterano de guerra de las tierras del norte. Debe salir en formato JSON."
}

# Llamada post
print("Enviando petición al LLM...")
respuesta = requests.post(url, json=payload)

# Imprimimos lo que devuelve el servidor
if respuesta.status_code == 200:
    print("¡Respuesta recibida!")
    print(respuesta.json())
else:
    print(f"Error {respuesta.status_code}: {respuesta.text}")