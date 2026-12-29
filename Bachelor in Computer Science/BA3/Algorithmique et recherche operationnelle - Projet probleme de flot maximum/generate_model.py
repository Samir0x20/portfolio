import sys
import os

class Graph:
    # class graph that creates graph with a dictionary
    def __init__(self, fileContent, fileSolutionName):
        self.fileContent = fileContent
        self.edges = fileContent[4:]
        self.nodes = int(fileContent[0][1])
        self.source = int(fileContent[1][1])
        self.sink = int(fileContent[2][1])
        self.arcs = int(fileContent[3][1])
        self.parent = [-1] * self.nodes
        self.graph = []
        self.bounds = []
        self.dictConstraints = {}
        self.visited = [False] * (self.nodes)
        self.fileSolutionName = fileSolutionName

    def addEdge(self):
        for node1, node2, capacity in self.edges:
            if((node1 != node2) and (node1 != self.sink) and (node2 != self.source) and (self.graph[node1][node2] == 0)):
                self.graph[node1][node2] =  capacity

    def findSolution(self):
        self.setGraph()
        self.addEdge()
        self.generate_model()

    def findObjective(self):
        objective = ""

        for edge in range(self.nodes):
            if(self.graph[0][edge] > 0):
                var = " e_0" + "_" + str(edge) + " +"
                objective += var

        objective = objective[:-1]
        return objective
    
    def findConstraints(self):
        for node in range(self.nodes):
            self.dictConstraints[node] = ""

        for node in range(self.nodes):
            for edge in range(self.nodes):
                if(self.graph[node][edge] > 0):
                    if((edge != node) and (node != self.sink) and (edge != self.source)):
                        self.dictConstraints[node] += " -" + " e_" + str(node) + "_" + str(edge)
                        self.dictConstraints[edge] += " +" + " e_" + str(node) + "_" + str(edge) 

    def setGraph(self):
        # Nous faisons ceci car python copy la sous liste quand nous utilisons la forme [[]*10]*10.
        # [1][2] = 2 changera tous les deuxieme index des sous liste en 2.

        for i in range(self.nodes):
            self.graph.append([])
            self.bounds.append([])
            for j in range(self.nodes):
                self.graph[i].append(0)
                
    def getGraph(self):
        return self.graph

    def generate_model(self):
        file = open(self.fileSolutionName, "w")
        
        #Trouver et ecrire l'objective a maximiser 
        file.write("Maximize" + "\n")
        obj = self.findObjective()
        file.write("    obj:" + obj + "\n")

        #Trouver et ecrire les contraintes 
        self.findConstraints()
        file.write("Subject To" + "\n")
        for key in self.dictConstraints:
            if(self.dictConstraints[key] != "" and key != self.source and key != self.sink):
                constraint = self.dictConstraints[key]
                file.write("    s.c_" + str(key) + ": " + constraint[2:] + " = 0" + "\n")
            
        #Ecrire les limites des differents variables du probleme 
        file.write("Bounds" + "\n")
        for node1, node2, capacity in self.edges:
            if((node1 != node2) and (node1 != self.sink) and (node2 != self.source) and (node2 not in self.bounds[node1])):
                file.write("    0 <=" + " e_" + str(node1) + "_" + str(node2) + " <= " + str(capacity) +"\n")
                self.bounds[node1].append(node2)
        file.write("End" + "\n")
        file.close()

def stringToInt(content):
    newContent = []
    for ele in content:
        newContent.append(int(ele))   
    return newContent

if __name__ == "__main__":
    fileContent = []
    fileName = sys.argv[1]
    fileNameParm = fileName[:-4].split("-")

    node = fileNameParm[1]
    density = fileNameParm[2]
    
    fileLPName = "model-" + node + "-" + density + ".lp"
    fileSolName = "model-" + node + "-" + density + ".sol"
    with open(fileLPName, 'w') as f:
        f.close()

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
    
    graph = Graph(fileContent, fileLPName)
    graph.findSolution()
    os.system("glpsol --lp "+ fileLPName + " -o " + fileSolName)
