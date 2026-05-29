import networkx as nx
import numpy as np

Grafo = nx.DiGraph()

nodos = [
    "Azul", "Verde_Izq", "Rojo", "Naranja", "Amarillo", "Verde_Der",
    "Morado1", "Morado2", "Morado3", "Morado4", "Morado5"
]
Grafo.add_nodes_from(nodos)
aristas = [
    # Conexiones principales
    ("Rojo", "Naranja"),
    ("Naranja", "Rojo"),
    
    ("Amarillo", "Rojo"),
    ("Amarillo", "Verde_Izq"),
    ("Amarillo", "Verde_Der"),
    
    ("Verde_Izq", "Rojo"),
    ("Verde_Izq", "Azul"),
    
    ("Verde_Der", "Rojo"),
    ("Verde_Der", "Amarillo"),
    
    # Morados
    ("Morado1", "Rojo"),
    ("Morado1", "Amarillo"),
    ("Morado2", "Rojo"),          
    ("Morado3", "Rojo"),
    ("Morado3", "Amarillo"),
    ("Morado4", "Amarillo"),      
    ("Morado5", "Amarillo")       
]

Grafo.add_edges_from(aristas)

A = nx.to_numpy_array(Grafo, dtype=float)

print("MATRIZ A")
print(A)

n = len(A)
P = np.zeros((n, n))

for i in range(n):
    suma_fila = np.sum(A[i])
    if suma_fila > 0:
        P[i] = A[i] / suma_fila
    else:
        P[i] = np.ones(n) / n 

print("\nMATRIZ DE TRANSICION P")
print(P)

alpha = 0.85
G = alpha * P + (1 - alpha) * (1 / n)

print("\nMATRIZ DE GOOGLE G")
print(G)

valores, vectores = np.linalg.eig(G.T)

print("\nAUTOVALORES")
print(valores)

indice = np.argmin(np.abs(valores - 1))
v = np.real(vectores[:, indice])   

print("\nAUTOVECTOR ASOCIADO")
print(v)

e = v / np.sum(v)

print("\nVECTOR PAGERANK")
for i in range(n):
    print(f"{nodos[i]:12} --> {e[i]:.6f}")

max_index = np.argmax(e)
print(f"\nNodo con mayor PageRank: {nodos[max_index]} (valor = {e[max_index]:.6f})")
