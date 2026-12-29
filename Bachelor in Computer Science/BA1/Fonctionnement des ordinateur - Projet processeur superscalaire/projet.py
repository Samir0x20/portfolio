
P1 = [-1, -1, -1, -1, -1]
P2 = [-1, -1, -1, -1, -1]
REG = [0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
MEMOIRE = [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
ligne = []
mot = ""


for i in open(input()) :
    for m in i :
        if m != "\n":
            mot += m
        else :
            ligne.append(mot)
            mot = ""
tous = []
for i in ligne:
    a = i.split(" ")
    tous.append(a)
n = 0
D =({})
instruction = []
while n < len(tous):
    m = [tous[n][0], n]
    instruction.append(m)
    D[n] = tous[n][0]
    n += 1
def printState(c, p1, p2, Reg, Mem):
    print("Cycle:")
    print(c)
    print("Pipeline 1:")
    print(p1)
    print("Pipeline 2:")
    print(p2)
    print("Registres:")
    print(Reg)
    print("Memoire:")
    print(Mem)



def pipelines(ligne, P,x):
    if ligne !=1 :
        if x < len(instruction)  :
            if P == P1:
                if instruction[x][1] not in P:
                    if x % 2 == 0:
                        P[0] = instruction[x][1]

            elif P == P2:
                if instruction[x][1] not in P:
                    if x % 2 != 0:
                        P[0] = instruction[x][1]

    elif ligne == 1 :
        if P == P1 :
            P[0] = instruction[x][1]
        else :
            P[0] = instruction[x][1]





def deplacement(cycle,P):
    n = 3
    if cycle != 1:
        while n >= 0:
            P[n], P[n + 1] = P[n + 1], P[n]


            n -= 1





def instru(i):
    if D[i] == "LOAD":
        REG[int(tous[i][1][1])] = MEMOIRE[int(tous[i][2])]
    elif D[i] == "MVC" :
        REG[int(tous[i][1][1])] = int(tous[i][2])
    elif D[i] == "STORE":
        MEMOIRE[int(tous[i][1])] = REG[int(tous[i][2][1])]
    elif D[i] == "MOVE":
        REG[int(tous[i][1][1])] = REG[int(tous[i][2][1])]
    elif D[i] == "IMUL":
        REG[int(tous[i][1][1])] = (REG[int(tous[i][2][1])] * REG[int(tous[i][1][1])])
    elif D[i] == "IADD":
        REG[int(tous[i][1][1])] = (REG[int(tous[i][2][1])] + REG[int(tous[i][1][1])])




def terminer(c):
    x = 0
    if c >= 2:
        for i in P1:
            if i == -1:
                x += 1
            else:
                x -= 1
        for u in P2:
            if u == -1 :
                x += 1
            else :
                x -= 1
        if x == 10:
            return 1
    return 0


def verifie(c,g,h):
    res = None

    if P1[3] != -1 and D[P1[3]] == "LOAD" and h > 0:
        if tous[P2[1]][1] not in tous[P1[3]][1]  and h == 1:
           deplacement(c,P2)
        if h == 2 :
            n = 2
            o = 1
            while o <= 2:
                P1[n], P1[n + o] = P1[n + o], P1[n]
                P2[n], P2[n + o] = P2[n + o], P2[n]
                o += 1

            res = False
    elif P2[3] != -1 and D[P2[3]] == "LOAD" and  h > 0:

        if h == 2:
            n = 2
            o = 1
            while o <= 2:
                P2[n], P2[n + o] = P2[n + o], P2[n]
                o += 1
            res = False

    elif P1[1] != -1 and P2[1] != -1 and P1[1] < P2[1]:
        if D[P1[1]] == "IMUL" or D[P1[1]] == "IADD":
            if g > 0 and P2[2] != -1 and D[P2[2]] == "IMUL":
                if g == 3:
                    n = 2
                    o = 1
                    while o <= 2:
                        P1[n], P1[n + o] = P1[n + o], P1[n]
                        P2[n], P2[n + o] = P2[n + o], P2[n]
                        o += 1
                    return True

            else:
                if P1[2] != -1 or P1[3] != -1 or P1[4] != -1 or P2[2] != -1 or P2[3] != -1 or P2[4] != -1:
                    n = 2
                    o = 1
                    while o <= 2:
                        P1[n], P1[n + o] = P1[n + o], P1[n]
                        P2[n], P2[n + o] = P2[n + o], P2[n]
                        o += 1
                else:
                    deplacement(c, P1)
        elif D[P2[1]] == "IMUL" or D[P2[1]] == "IADD":
            if P2[2] != -1 or P2[3] != -1 or P2[4] != -1:
                deplacement(c, P1)
            n = 2
            o = 1
            while o <= 2:
                P2[n], P2[n + o] = P2[n + o], P2[n]
                o += 1
        elif tous[P1[1]][1] in tous[P2[1]][2]:
            deplacement(c,P1)
        else:
            deplacement(c, P1)
            deplacement(c, P2)

    elif P1[1] != -1 and P2[1] != -1 and P1[1] > P2[1]:
        if D[P2[1]] == "IMUL" or D[P2[1]] == "IADD":
            if g > 0 and P1[1] != -1 and P1[2] == "IMUL":
                if g == 3:
                    instru(P2[2])
                    n = 2
                    o = 1
                    while o <= 2:
                        P1[n], P1[n + o] = P1[n + o], P1[n]
                        P2[n], P2[n + o] = P2[n + o], P2[n]
                        o += 1
                    return True
            else:
                if P2[2] != -1 or P2[3] != -1 or P2[4] != -1 or P1[2] != -1 or P1[3] != -1 or P1[4] != -1:
                    n = 2
                    o = 1
                    while o <= 2:
                        P1[n], P1[n + o] = P1[n + o], P1[n]
                        P2[n], P2[n + o] = P2[n + o], P2[n]
                        o += 1
                elif D[P1[1]] == "IMUL" or D[P1[1]] == "IADD":
                    deplacement(c, P2)
                    n = 2
                    o = 1
                    while o <= 2:
                        P1[n], P1[n + o] = P1[n + o], P1[n]
                        o += 1
                else:
                    deplacement(c, P2)
        else:
            deplacement(c, P1)
            deplacement(c, P2)

    elif P1[1] == -1 and P2[1] != -1:
        if D[P2[1]] == "IMUL" or D[P2[1]] == "IADD" or D[P2[1]] == "STORE":
            if g > 0 and P1[1] == -1 and D[P1[2]] == "IMUL":
                if g == 3:
                    n = 2
                    o = 1
                    while o <= 2:
                        P1[n], P1[n + o] = P1[n + o], P1[n]
                        P2[n], P2[n + o] = P2[n + o], P2[n]
                        o += 1
                    return True

            elif P2[2] != -1 or P2[3] != -1 or P2[4] != -1 or P1[2] != -1 or P1[3] != -1 or P1[4] != -1:
                n = 2
                o = 1
                while o <= 2:
                    P1[n], P1[n + o] = P1[n + o], P1[n]
                    o += 1
            else:
                deplacement(c, P2)
        elif 0 in P1 and tous[0][1] in tous[1][2]:
            deplacement(c,P1)
        else :
            deplacement(c,P1)
            deplacement(c,P2)

    elif P1[1] != -1 and P2[1] == -1:
        if D[P1[1]] == "IMUL" or D[P1[1]] == "IADD" or D[P1[1]] == "STORE":
            if P2[2] != -1 or P2[3] != -1 or P2[4] != -1 or P1[2] != -1 or P1[3] != -1 or P1[4] != -1:
                n = 2
                o = 1
                while o <= 2:
                    P2[n], P2[n + o] = P2[n + o], P2[n]
                    o += 1
            else:
                deplacement(c, P1)
        else:
            deplacement(c, P1)
            deplacement(c, P2)



    elif P1[1] == -1 and P2[1] == -1:
        if P1[3] != -1 and D[P1[3]] == "LOAD":

            if h == 1:

                n = 2
                o = 1
                while o <= 2:
                    P1[n], P1[n + o] = P1[n + o], P1[n]
                    o += 1
        elif P2[3] != -1 and D[P2[3]] == "LOAD":

            if h == 1:

                n = 2
                o = 1
                while o <= 2:
                    P2[n], P2[n + o] = P2[n + o], P2[n]
                    o += 1
        else:
            deplacement(c, P1)
            deplacement(c, P2)


    return res








def big_cycle():
    fin = 0
    x = 0
    c = 1
    g = 0
    h = 0


    while fin == 0 :
        for i in instruction:
            if P1[4] == i[1] and D[P1[4]] != "STORE":
                instru(i[1])
                P1[4] = -1
            if P2[4] == i[1] and D[P2[4]] != "STORE":
                instru(i[1])
                P2[4] = -1
            if P1[4] != -1 and D[P1[4]] == "STORE":
                P1[4] = -1
            if P2[4] != -1 and D[P2[4]] == "STORE":
                P2[4] = -1
            if P1[3] != -1 and D[P1[3]] == "STORE":
                instru(P1[3])
            if P2[3] != -1 and D[P2[3]] == "STORE":
                instru(P2[3])



        if (P1[1] != -1 and  P2[2] != -1 and D[P2[2]] == "IMUL") or (P2[1] != -1 and P1[2] != -1 and D[P1[2]] == "IMUL"):
            g += 1
        elif (P1[2] != -1 and P1[1] == -1 and D[P1[2]] == "IMUL") or (P2[2] != -1 and P2[1] == -1 and D[P2[2]] == "IMUL"):
            g += 1
        if (P1[3] != -1 and D[P1[3]] == "LOAD") or (P2[3] != -1 and D[P2[3]] == "LOAD"):
            h += 1



        if verifie(c, g,h) == False :
            h = 0
        if g == 3:
            g = 0


        pipelines(c,P1,x)
        x += 1
        pipelines(c, P2,x)
        x += 1

        print()
        printState(c, P1, P2, REG, MEMOIRE)
        c += 1



        fin = terminer(c)
big_cycle()



