
import json
import os
import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import math

folder_path = os.path.dirname(os.path.abspath(__file__))

def analyzeTime(data, analysis):
    print("hello")

    t1 = data[0]['timestamp']
    for d in data:
        tmp = d['timestamp']
        t2 = tmp
        rst = t2 - t1
        t1 = t2
        analysis.append({math.trunc(rst)})


def paintTimeAnalysis(analysis):
    
    tmpx = [0]
    tmpy = []
    max = 0

    cont = 0
    for i in analysis:
        # x
        cont += 1
        tmpx.append(cont)

        # y
        for y in i:
            if(y != 0):
                tmpy.append(y)
                if(y > max):
                    max = y


    # quitamos los dos ultimos (para que tengan el mismo tamaño y obviar el 0 inicial)
    tmpx.pop(-1)
    tmpx.pop(-1)

    ypoints = np.array(tmpy)
    xpoints = np.array(tmpx)

    print(xpoints)
    print(ypoints)
    
    plt.plot(xpoints, ypoints)
    plt.ylim(0, max*2)
    output_filename = "delay.png"
    output_path = os.path.join(folder_path, output_filename)
    plt.savefig(output_path, bbox_inches='tight')
    plt.close()


def analizar_telemetria_completa():
    print("\n====================")
    print("ANÁLISIS")
    print("====================")

    archivos_validos = 0

    for filename in os.listdir(folder_path):
        if filename.startswith("tfgp") and filename.endswith(".jsonl"):
            # abre el archivo
            archivos_validos += 1
            file_path = os.path.join(folder_path, filename)
            
            with open(file_path, "r", encoding='utf-8') as f:
                data = [json.loads(line) for line in f]

            # finaliza el analisis
            print("\n====================")
            print(f"REPORTE DE ARCHIVO: {filename}")
            print("====================\n")

            # analizamos el timpo de espera entre las peticiones
            TimeAnalysis = []
            analyzeTime(data, TimeAnalysis)
            print(TimeAnalysis)

            paintTimeAnalysis(TimeAnalysis)

            #for p in resumen:
            #    print(f"Tiempo medio reacción: {p:.2f} seg\n")


            
    print("\n====================")
    print("ANÁLISIS COMPLETADO")
    print("====================")

if __name__ == "__main__":
    analizar_telemetria_completa()