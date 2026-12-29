import sys
from copy import *

sys.setrecursionlimit(10**6)

class Graph:
    # Class graph qui contient le graph sous la forme d'une liste de liste
    def __init__(self, fileContent, fileSolutionName):
        self.fileContent = fileContent
        self.edges = fileContent[4:]
        self.nodes = int(fileContent[0][1])
        self.source = int(fileContent[1][1])
        self.sink = int(fileContent[2][1])
        self.arcs = int(fileContent[3][1])
        self.graph_capacity = []
        self.graph_flow = []
        self.fileSolutionName = fileSolutionName
        self.setGraph()
        self.addEdge()
        self.marked = [-1] * int(self.nodes)

    def findSolution(self):
        max_flow = self.chemin_augmentant()
        self.exportSolution(max_flow)

    def exportSolution(self, max_flow):
        #Ecrire la solution dans un fichier. Le contenu du fichier sera le flot maximum et le flot de chaque arc
        file = open(self.fileSolutionName, "w")
        file.write("Le flot maximum est de : " + str(max_flow) + "\n")
        file.write("arc | flot | capacité \n")
        for i in range(self.nodes):
            for j in range(self.nodes):
                if(self.graph_flow[i][j] > 0):
                    file.write(str(i) + " " + str(j) + " | " + str(self.graph_flow[i][j]) + " | " + str(self.graph_capacity[i][j]) + " " +"\n")
        file.close()

    def setGraph(self):
        # Nous faisons ceci car python copy la sous liste quand nous utilisons la forme [[]*10]*10.
        # [1][2] = 2 changera tous les deuxieme index des sous liste en 2.
    
        for i in range(self.nodes):
            self.graph_capacity.append([])
            self.graph_flow.append([])
            for j in range(self.nodes):
                self.graph_capacity[i].append(0)
                self.graph_flow[i].append(0)

    def addEdge(self):
        for node1, node2, capacity in self.edges:
            # ignore les boubles et ignore les arcs du puits vers j
            if((node1 != node2) and (node2 != self.source) and (node1 != self.sink) and (self.graph_capacity[node1][node2] == 0)): 
                self.graph_capacity[node1][node2] =  capacity
        
    def getGraph(self):
        return self.graph_capacity
    
    def isSinkMarked(self):
        if self.marked[self.sink] != -1:
            return True
        return False
    
    def marking_phase(self):
        # phase de marquage. Permet de trouver un chemin de la source vers puits.
        queue = []
        queue.append(self.source)
        self.marked = [-1] * int(self.nodes) #l'index represente le node, le contenu de la sous liste est le edge et le flot
        self.marked[0] = [self.source, float("Inf")]
        isSinkVisited = False

        while queue and not isSinkVisited:
            node = queue.pop(0)
            
            for edge, capacity in enumerate(self.graph_capacity[node]):# arc en avant
                if self.marked[edge] == -1:
                    if self.graph_flow[node][edge] < capacity and capacity != 0 :
                        alphaj = min(self.marked[node][1], capacity - self.graph_flow[node][edge]) 
                        self.marked[edge] = [node, alphaj, edge]
                        queue.append(edge)
                        

            for edge, capacity in enumerate(self.graph_capacity[node]):# arc en arriere
                if self.marked[edge] == -1:
                    if self.graph_flow[edge][node] > 0 and self.graph_capacity[edge][node] != 0: 
                        alphaj = min(self.marked[node][1], self.graph_flow[node][edge])
                        self.marked[edge] = [node, alphaj, edge]
                        queue.append(edge)
        
            isSinkVisited = self.isSinkMarked()

        return isSinkVisited
    
    def increase_phase(self):
        #reduire la capacité des arcs du chemin par le flow que sink a reçu
        j = self.sink
        min_flow = self.marked[j][1]
        while j != self.source:
            i = self.marked[j][0]
            if self.marked[i] != -1:
                self.graph_flow[i][j] += min_flow
            elif self.marked[i] == -1:
                self.graph_flow[j][i] -= min_flow
            j = i

    def chemin_augmentant(self):
        while self.marking_phase(): # cherche un chemin de la source vers le puits
            self.increase_phase() # augmente le flot envoyé au puits dans tout le chemin
        return sum(self.graph_flow[0])
    
def stringToInt(content):
    newContent = []
    for ele in content:
        newContent.append(int(ele))   
    return newContent


if __name__ == "__main__":
    fileContent = []
    fileName = sys.argv[1]
    #separe le nom du fichier en parametre, pour extrait le nombre de sommet et la densité
    fileNameParm = fileName[:-4].split("-") 

    node = fileNameParm[1]
    density = fileNameParm[2]

    fileSolutionName = "model-" + node + "-" + density + ".path"
    #crée le fichier
    with open(fileSolutionName, 'w') as f:
        f.close()

    #extrait le contenu du fichier en parametre
    file = open(fileName, "r")
    index = 0
    for line in file:
        content = line[:-1].split(" ")
        if(index >= 4):
            newContent = stringToInt(content)
            fileContent.append(newContent)
        else:
            fileContent.append(content)
        index += 1
    file.close()
    
    graph = Graph(fileContent, fileSolutionName)
    graph.findSolution()