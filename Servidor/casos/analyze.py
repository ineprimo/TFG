
import json
import os
import pandas as pd
import matplotlib as mlp
import matplotlib.pyplot as plt
import matplotlib.pyplot as colormaps
import numpy as np
import math

folder_path = os.path.dirname(os.path.abspath(__file__))
color = ['turquoise','lightcoral', 'palegreen', 'pink', 'mediumpurple', 'khaki', 'cadetblue', 'salmon', 'aquamarine', 'navajowhite']

def analyzeTime(data, analysis):

    sol = []
    t1 = data[0]['timestamp']
    for d in data:
        tmp = d['timestamp']
        t2 = tmp
        rst = t2 - t1
        t1 = t2
        sol.append({math.trunc(rst)})
    analysis.append(sol)

def paintTimeAnalysis(analysis):

    max = 0
    casecount = 1
    cases = []
    colorcont = 0

    for i in analysis:
        tmpx = [0]
        tmpy = []
        cont = 0

        for j in i:
            # x
            cont += 1
            tmpx.append(cont)

            # y
            for y in j:
                if(y != 0):
                    tmpy.append(y)
                    if(y > max):
                        max = y

        # quitamos los dos ultimos (para que tengan el mismo tamaño y obviar el 0 inicial)
        tmpx.pop(-1)
        tmpx.pop(-1)

        xpoints = np.array(tmpx)
        ypoints = np.array(tmpy)   
        plt.plot(xpoints, ypoints, color=color[colorcont])

        cases.append('caso ' + str(casecount))
        casecount += 1

        colorcont += 1
        if colorcont > len(color):
            colorcont = 0


    plt.ylim(0, max*2)
    print(cases)
    plt.legend(cases)

    plt.xlabel("Solicitudes al modelo de lenguaje")
    plt.ylabel("Tiempo de espera en milisegundos")
    plt.title("Tiempo de espera entre solicitudes")


    output_filename = "delay.png"
    output_path = os.path.join(folder_path, output_filename)
    plt.savefig(output_path, bbox_inches='tight')
    plt.close()


def analyzeType(data, result):
    be = 0
    de = 0
    re = 0
    first = True
    sol = []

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

    sol.append(be)
    sol.append(de)
    sol.append(re)

    result.append(sol)

def paintTypeAnalysis(result):
    cont = 1
    colorcont = 0
    for i in result:
        x = np.array(["evaluar beliefs", "evaluar desires", "generar respuesta"])
        y = np.array(i)

        plt.bar(x,y, color=color[colorcont])
        colorcont += 1
        if colorcont > len(color):
            colorcont = 0

        plt.ylim(0, 30)

        plt.title("Cantidad de solicitudes por tipo, caso " + str(cont))
        plt.xlabel("Tipo de solicitud")
        plt.ylabel("Cantidad de solicitudes")
        
        output_filename = "type" + str(cont) + ".png"
        cont += 1
        output_path = os.path.join(folder_path, output_filename)

        plt.savefig(output_path, bbox_inches='tight')
        plt.close()


def analyzeTypeDelay(data, analysis):
    sol = [[],[],[]]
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
            sol[0].append({math.trunc(rst)})
        elif(d['endpoint'] == "/evaluar_desires"):
            sol[1].append({math.trunc(rst)})
        else:
            sol[2].append({math.trunc(rst)})

    analysis.append(sol)          

def paintTypeDelay(analysis):
    colorcont = 0
    cont = 1

    for i in analysis:
        be = i[0]
        de = i[1]
        re = i[2]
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

        plt.bar(x,y, color=color[colorcont])
        colorcont += 1
        if colorcont > len(color):
            colorcont = 0

        plt.ylim(0, 8000)

        plt.xlabel("Tipo de solicitud")
        plt.ylabel("Tiempo de espera en milisegundos")
        plt.title("Tiempo de espera por tipo de solicitud, caso " + str(cont))

        output_filename = "typeDelay" + str(cont) + ".png"
        cont += 1
        output_path = os.path.join(folder_path, output_filename)



        plt.savefig(output_path, bbox_inches='tight')
        plt.close()


def analizar_telemetria_completa():
    print("\n====================")
    print("ANÁLISIS")
    print("====================")

    archivos_validos = 0
    TimeAnalysis = []
    result = []
    typeDelay = []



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
            analyzeTime(data, TimeAnalysis)

            # analizamos los tipos de eventos
            analyzeType(data, result)

            # analizamos la media de delay por peticion
            analyzeTypeDelay(data, typeDelay)


    MAX = 0
    paintTimeAnalysis(TimeAnalysis)
    paintTypeAnalysis(result)
    paintTypeDelay(typeDelay)

            
    print("\n====================")
    print("ANÁLISIS COMPLETADO")
    print("====================")

if __name__ == "__main__":
    analizar_telemetria_completa()