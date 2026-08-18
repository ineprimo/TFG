
import json
import os
import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import math

folder_path = os.path.dirname(os.path.abspath(__file__))

def analyzeTime(data, analysis):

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
    
    plt.plot(xpoints, ypoints)
    plt.ylim(0, max*2)
    output_filename = "delay.png"
    output_path = os.path.join(folder_path, output_filename)
    plt.savefig(output_path, bbox_inches='tight')
    plt.close()


def analyzeType(data, result):
    be = 0
    de = 0
    re = 0
    first = True

    for d in data:
        # nos saltamos el primer valor (siempre 0)
        if first:
            first = False
            continue

        t = d['endpoint']
        if(t == "/evaluar_beliefs"):
            be += 1
        elif(t == "/evaluar_desires"):
            de += 1
        else:
            re += 1

    result.append(be)
    result.append(de)
    result.append(re)

def paintTypeAnalysis(result):
    x = np.array(["evaluar beliefs", "evaluar desires", "generar respuesta"])
    y = np.array(result)
    plt.bar(x,y)
    output_filename = "type.png"
    output_path = os.path.join(folder_path, output_filename)
    plt.savefig(output_path, bbox_inches='tight')
    plt.close()


def analyzeTypeDelay(data, analysis):
    analysis.append([])
    analysis.append([])
    analysis.append([])
    first = True

    t1 = data[0]['timestamp']
    for d in data:

        # nos saltamos el primer valor (siempre 0)
        if first:
            first = False
            continue

        tmp = d['timestamp']
        t2 = tmp
        rst = t2 - t1
        t1 = t2



        if(d['endpoint'] == "/evaluar_beliefs"):
            analysis[0].append({math.trunc(rst)})
        elif(d['endpoint'] == "/evaluar_desires"):
            analysis[1].append({math.trunc(rst)})
        else:
            analysis[2].append({math.trunc(rst)})


def paintTypeDelay(analysis):
    be = analysis[0]
    de = analysis[1]
    re = analysis[2]
    sum = 0

    for i in be:
        sum += i.pop()
    if(len(be) > 0):
        medBe = sum/len(be)
    else:
        medBe = 0
    sum = 0

    for i in de:
        sum += i.pop()
    if(len(de) > 0):
        medDe = sum/len(de)
    else:
        medDe = 0
    sum = 0

    for i in re:
        sum += i.pop()
    if(len(re) > 0):
        medRe = sum/len(re)
    else:
        medRe = 0



    x = np.array(["evaluar beliefs", "evaluar desires", "generar respuesta"])
    y = np.array([medBe, medDe, medRe])
    plt.bar(x,y)
    output_filename = "typeDelay.png"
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
            paintTimeAnalysis(TimeAnalysis)


            # analizamos los tipos de eventos
            result = []
            analyzeType(data, result)
            paintTypeAnalysis(result)


            # analizamos la media de delay por peticion
            typeDelay = []
            analyzeTypeDelay(data, typeDelay)
            print(typeDelay)
            paintTypeDelay(typeDelay)


            
    print("\n====================")
    print("ANÁLISIS COMPLETADO")
    print("====================")

if __name__ == "__main__":
    analizar_telemetria_completa()