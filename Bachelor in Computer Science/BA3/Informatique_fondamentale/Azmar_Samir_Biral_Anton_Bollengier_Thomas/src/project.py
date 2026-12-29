from utils import *
from tests import *

from automata.fa.fa import FA
from automata.fa.dfa import DFA
from automata.fa.nfa import NFA

from pysat.solvers import Minisat22, Minicard
from pysat.formula import CNF, CNFPlus, IDPool

from pysat.card import CardEnc, EncType


# Q2
def gen_aut(alphabet: str, pos: list[str], neg: list[str], k: int) -> DFA:
    myvpool = IDPool() 
    cnf = CNF() 

    
#Chaque lettre d’un mot w de P correspond à au moins un état:
    for w in range(len(pos)):
        for l in range(len(pos[w])):
            d = []
            for q in range(k):
                d.append(myvpool.id((0, q, w, l+1)))
            cnf.append(d)


#Chaque lettre d’un mot w de P et N correspond à au plus un état:
    for w in range(len(pos)):
        for l in range(len(pos[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    if q0 != q1:
                        cnf.append([-myvpool.id((0, q0, w, l+1)), -myvpool.id((0, q1, w, l+1))])
            
    for w in range(len(neg)):
        for l in range(len(neg[w])):
            for q0 in range(k):
                for q1 in range(k):
                    if q0 != q1:
                        cnf.append([-myvpool.id((1, q0, w, l+1)), -myvpool.id((1, q1, w, l+1))])

#L'état initial est toujours l'état q0:
    for w in range(len(pos)):
        cnf.append([myvpool.id((0, 0, w, 0))])

    for w in range(len(neg)):
        cnf.append([myvpool.id((1, 0, w, 0))])


#Si une exécution existe où une lettre l d’un mot w mène d’un ́etat q0 à un ́etat q1, 
#il existe une transition correspondant à cette lettre menant de q0 à q1
    for w in range(len(pos)):
        for l in range(len(pos[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    cnf.append([-myvpool.id((0, q0, w, l)), -myvpool.id((0, q1, w, l+1)), myvpool.id((q0, q1, pos[w][l]))])

    for w in range(len(neg)):
        for l in range(len(neg[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    cnf.append([-myvpool.id((1, q0, w, l)), -myvpool.id((1, q1, w, l+1)), myvpool.id((q0, q1, neg[w][l]))])

#Si une exécution existe menant à un état q0 avec une lettre l-1, et il existe une transition 
# commençant à q0 de lettre $l$ menant vers un état q1, alors il existe alors une exécution 
# menant à l'état q1 de lettre l

    for w in range(len(pos)):
        for l in range(len(pos[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    cnf.append([-myvpool.id((0, q0, w, l)), myvpool.id((0, q1, w, l+1)), -myvpool.id((q0, q1, pos[w][l]))])

    for w in range(len(neg)):
        for l in range(len(neg[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    cnf.append([-myvpool.id((1, q0, w, l)), myvpool.id((1, q1, w, l+1)), -myvpool.id((q0, q1, neg[w][l]))])

#Si une exécution n’existe pas pour une lettre l d’un mot w pour tous les ́etats q0 (c’est à dire, il
#n’existe pas de transition de lettre w[l-1] pour l’état précédent), il n’existe pas d’exécution pour la
#lettre l+1 du même mot.

    for w in range(len(pos)):
        for l in range(len(pos[w])):
                 
            for q1 in range(k):
                d = [-myvpool.id((0, q1, w, l+1))] 
                for q0 in range(k):
                    d.append(myvpool.id((0, q0, w, l)))
                cnf.append(d)

    for w in range(len(neg)):
        for l in range(len(neg[w])):
                 
            for q1 in range(k):
                d = [-myvpool.id((1, q1, w, l+1))] 
                for q0 in range(k):
                    d.append(myvpool.id((1, q0, w, l)))
                cnf.append(d)

#Au plus une transition par indice de chaîne de caractère de P et N:
    for l in alphabet:
        for q0 in range(k):
            for q1 in range(k):
                for q2 in range(k):
                    if q1 != q2:
                        cnf.append([-myvpool.id((q0, q1, l)), -myvpool.id((q0, q2, l))])


#L’état final d’une exécution d’un mot de P est un ́etat acceptant:
    for w in range(len(pos)):
        for q in range(k):
            cnf.append([-myvpool.id((0, q, w, len(pos[w]))), myvpool.id((q))])


#L’état final d’une exécution d’un mot de N est un ́etat non acceptant:         
    for w in range(len(neg)):
        for q in range(k):
            cnf.append([-myvpool.id((1, q, w, len(neg[w]))), -myvpool.id((q))])


    sol = Minisat22()
    sol.append_formula(cnf.clauses)
    solution = sol.solve()
    model = sol.get_model()
    
    if(solution):
        #crée l'automate

        initial_state = 'q0'

        input_symbols = set()
        for l in alphabet:
            input_symbols.add(l)
        

        states = set()
        for etat in range(k):
            states.add("q"+str(etat))


        final_states = set()
        for q in range(k):
            if myvpool.id((q)) in model:
                final_states.add("q"+str(q))


        transitions = {}

        for i in range(k):
            transitions["q"+str(i)] = {}

        for q0 in range(k):
            for q1 in range(k):
                for l in alphabet:
                    if myvpool.id((q0, q1, l)) in model: 
                        transitions["q"+str(q0)] = {l : "q"+str(q1)} if "q"+str(q0) not in transitions.keys() else transitions["q"+str(q0)] | {l : "q"+str(q1)}

        dfa = DFA(states=states, 
                  input_symbols=input_symbols, 
                  transitions=transitions, 
                  initial_state=initial_state, 
                  final_states=final_states, 
                  allow_partial=True)
        return dfa
    
    else:
        return None


# Q3
def gen_minaut(alphabet: str, pos: list[str], neg: list[str]) -> DFA:
    max_k = 0

    for mot in pos:
        if(len(mot) > max_k):
            max_k = len(mot)

    for mot in neg:
        if(len(mot) > max_k):
            max_k = len(mot)

    k = 1

    while k <= max_k+1: # pour un mot de taille m, il existe au maximum m+1 états
        myvpool = IDPool() 
        cnf = CNF() 

    #Chaque lettre d’un mot w de P correspond à au moins un état:
        for w in range(len(pos)):
            for l in range(len(pos[w])):
                d = []
                for q in range(k):
                    d.append(myvpool.id((0, q, w, l+1)))
                cnf.append(d)

    #Chaque lettre d’un mot w de P et N correspond à au plus un état:
        for w in range(len(pos)):
            for l in range(len(pos[w])):     
                for q0 in range(k):
                    for q1 in range(k):
                        if q0 != q1:
                            cnf.append([-myvpool.id((0, q0, w, l+1)), -myvpool.id((0, q1, w, l+1))])
                
        for w in range(len(neg)):
            for l in range(len(neg[w])):
                for q0 in range(k):
                    for q1 in range(k):
                        if q0 != q1:
                            cnf.append([-myvpool.id((1, q0, w, l+1)), -myvpool.id((1, q1, w, l+1))])

    #L'état initial est toujours l'état q0:
        for w in range(len(pos)):
            cnf.append([myvpool.id((0, 0, w, 0))])

        for w in range(len(neg)):
            cnf.append([myvpool.id((1, 0, w, 0))])


    #Si une exécution existe où une lettre l d’un mot w mène d’un ́etat q0 à un ́etat q1, 
    #il existe une transition correspondant à cette lettre menant de q0 à q1
        for w in range(len(pos)):
            for l in range(len(pos[w])):     
                for q0 in range(k):
                    for q1 in range(k):
                        cnf.append([-myvpool.id((0, q0, w, l)), -myvpool.id((0, q1, w, l+1)), myvpool.id((q0, q1, pos[w][l]))])

        for w in range(len(neg)):
            for l in range(len(neg[w])):     
                for q0 in range(k):
                    for q1 in range(k):
                        cnf.append([-myvpool.id((1, q0, w, l)), -myvpool.id((1, q1, w, l+1)), myvpool.id((q0, q1, neg[w][l]))])
                        
    #Si une exécution existe menant à un état q0 avec une lettre l-1, et il existe une transition 
    # commençant à q0 de lettre $l$ menant vers un état q1, alors il existe alors une exécution 
    # menant à l'état q1 de lettre l

        for w in range(len(pos)):
            for l in range(len(pos[w])):     
                for q0 in range(k):
                    for q1 in range(k):
                        cnf.append([-myvpool.id((0, q0, w, l)), myvpool.id((0, q1, w, l+1)), -myvpool.id((q0, q1, pos[w][l]))])

        for w in range(len(neg)):
            for l in range(len(neg[w])):     
                for q0 in range(k):
                    for q1 in range(k):
                        cnf.append([-myvpool.id((1, q0, w, l)), myvpool.id((1, q1, w, l+1)), -myvpool.id((q0, q1, neg[w][l]))])

    #Si une exécution n’existe pas pour une lettre l d’un mot w pour tous les ́etats q0 (c’est à dire, il
    #n’existe pas de transition de lettre w[l-1] pour l’état précédent), il n’existe pas d’exécution pour la
    #lettre l+1 du même mot.

        for w in range(len(pos)):
            for l in range(len(pos[w])):
                    
                for q1 in range(k):
                    d = [-myvpool.id((0, q1, w, l+1))] 
                    for q0 in range(k):
                        d.append(myvpool.id((0, q0, w, l)))
                    cnf.append(d)

        for w in range(len(neg)):
            for l in range(len(neg[w])):
                    
                for q1 in range(k):
                    d = [-myvpool.id((1, q1, w, l+1))] 
                    for q0 in range(k):
                        d.append(myvpool.id((1, q0, w, l)))
                    cnf.append(d)


    #Au plus une transition par indice de chaîne de caractère de P et N:
        for l in alphabet:
            for q0 in range(k):
                for q1 in range(k):
                    for q2 in range(k):
                        if q1 != q2:
                            cnf.append([-myvpool.id((q0, q1, l)), -myvpool.id((q0, q2, l))])


    #L’état final d’une exécution d’un mot de P est un ́etat acceptant:
        for w in range(len(pos)):
            for q in range(k):
                cnf.append([-myvpool.id((0, q, w, len(pos[w]))), myvpool.id((q))])


    #L’état final d’une exécution d’un mot de N est un ́etat non acceptant:         
        for w in range(len(neg)):
            for q in range(k):
                cnf.append([-myvpool.id((1, q, w, len(neg[w]))), -myvpool.id((q))])


        sol = Minisat22()
        sol.append_formula(cnf.clauses)
        solution = sol.solve()
        model = sol.get_model()
        
        if(solution):
            #crée l'automate

            initial_state = 'q0'

            input_symbols = set()
            for l in alphabet:
                input_symbols.add(l)
            

            states = set()
            for etat in range(k):
                states.add("q"+str(etat))


            final_states = set()
            for q in range(k):
                if myvpool.id((q)) in model:
                    final_states.add("q"+str(q))


            transitions = {}

            for i in range(k):
                transitions["q"+str(i)] = {}

            for q0 in range(k):
                for q1 in range(k):
                    for l in alphabet:
                        if myvpool.id((q0, q1, l)) in model:    
                            transitions["q"+str(q0)] = {l : "q"+str(q1)} if "q"+str(q0) not in transitions.keys() else transitions["q"+str(q0)] | {l : "q"+str(q1)}

            dfa = DFA(states=states, 
                    input_symbols=input_symbols, 
                    transitions=transitions, 
                    initial_state=initial_state, 
                    final_states=final_states, 
                    allow_partial=True)
            return dfa
        
        else:
            k+=1

    return None
    

# Q4
def gen_autc(alphabet: str, pos: list[str], neg: list[str], k: int) -> DFA:
    myvpool = IDPool() 
    cnf = CNF() 

    
#Chaque lettre d’un mot w de P et N correspond à au moins un état:
    for w in range(len(pos)):
        for l in range(len(pos[w])):
            d = []
            for q in range(k):
                d.append(myvpool.id((0, q, w, l+1)))
            cnf.append(d)

    for w in range(len(neg)):
        for l in range(len(neg[w])):
            d = []
            for q in range(k):
                d.append(myvpool.id((1, q, w, l+1)))
            cnf.append(d)


#Tous les états ont n transitions sortantes, n étant la taille de l'alphabet:
    for w in alphabet:
        for q0 in range(k):
            d = []
            for q1 in range(k):
                d.append(myvpool.id((q0, q1, w)))
            cnf.append(d)


#Chaque lettre d’un mot w de P et N correspond à au plus un état:
    for w in range(len(pos)):
        for l in range(len(pos[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    if q0 != q1:
                        cnf.append([-myvpool.id((0, q0, w, l+1)), -myvpool.id((0, q1, w, l+1))])
            
    for w in range(len(neg)):
        for l in range(len(neg[w])):
            for q0 in range(k):
                for q1 in range(k):
                    if q0 != q1:
                        cnf.append([-myvpool.id((1, q0, w, l+1)), -myvpool.id((1, q1, w, l+1))])

#L'état initial est toujours l'état q0:
    for w in range(len(pos)):
        cnf.append([myvpool.id((0, 0, w, 0))])

    for w in range(len(neg)):
        cnf.append([myvpool.id((1, 0, w, 0))])


#Si une exécution existe où une lettre l d’un mot w mène d’un ́etat q0 à un ́etat q1, 
#il existe une transition correspondant à cette lettre menant de q0 à q1:
    for w in range(len(pos)):
        for l in range(len(pos[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    cnf.append([-myvpool.id((0, q0, w, l)), -myvpool.id((0, q1, w, l+1)), myvpool.id((q0, q1, pos[w][l]))])

    for w in range(len(neg)):
        for l in range(len(neg[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    cnf.append([-myvpool.id((1, q0, w, l)), -myvpool.id((1, q1, w, l+1)), myvpool.id((q0, q1, neg[w][l]))])


#Au plus une transition par indice de chaîne de caractère de P et N:
    for l in alphabet:
        for q0 in range(k):
            for q1 in range(k):
                for q2 in range(k):
                    if q1 != q2:
                        cnf.append([-myvpool.id((q0, q1, l)), -myvpool.id((q0, q2, l))])


#L’état final d’une exécution d’un mot de P est un ́etat acceptant:
    for w in range(len(pos)):
        for q in range(k):
            cnf.append([-myvpool.id((0, q, w, len(pos[w]))), myvpool.id((q))])


#L’état final d’une exécution d’un mot de N est un ́etat non acceptant:         
    for w in range(len(neg)):
        for q in range(k):
            cnf.append([-myvpool.id((1, q, w, len(neg[w]))), -myvpool.id((q))])


    sol = Minisat22()
    sol.append_formula(cnf.clauses)
    solution = sol.solve()
    model = sol.get_model()
    
    
    if(solution):
        #crée l'automate

        initial_state = 'q0'

        input_symbols = set()
        for l in alphabet:
            input_symbols.add(l)
        

        states = set()
        for etat in range(k):
            states.add("q"+str(etat))


        final_states = set()
        for q in range(k):
            if myvpool.id((q)) in model:
                final_states.add("q"+str(q))
                

        transitions = {}

        for i in range(k):
            transitions["q"+str(i)] = {}

        for q0 in range(k):
            for q1 in range(k):
                for l in alphabet:
                    if myvpool.id((q0, q1, l)) in model: 
                        
                        transitions["q"+str(q0)] = {l : "q"+str(q1)} if "q"+str(q0) not in transitions.keys() else transitions["q"+str(q0)] | {l : "q"+str(q1)}


        dfa = DFA(states=states, 
                  input_symbols=input_symbols, 
                  transitions=transitions, 
                  initial_state=initial_state, 
                  final_states=final_states, 
                  allow_partial=True)
        return dfa
    
    else:
        return None

# Q5
def gen_autr(alphabet: str, pos: list[str], neg: list[str], k: int) -> DFA:
    myvpool = IDPool() 
    cnf = CNF() 

    
#Chaque lettre d’un mot w de P correspond à au moins un état:
    for w in range(len(pos)):
        for l in range(len(pos[w])):
            d = []
            for q in range(k):
                d.append(myvpool.id((0, q, w, l+1)))
            cnf.append(d)


#Chaque lettre d’un mot w de P et N correspond à au plus un état:
    for w in range(len(pos)):
        for l in range(len(pos[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    if q0 != q1:
                        cnf.append([-myvpool.id((0, q0, w, l+1)), -myvpool.id((0, q1, w, l+1))])
            
    for w in range(len(neg)):
        for l in range(len(neg[w])):
            for q0 in range(k):
                for q1 in range(k):
                    if q0 != q1:
                        cnf.append([-myvpool.id((1, q0, w, l+1)), -myvpool.id((1, q1, w, l+1))])

#L'état initial est toujours l'état q0:
    for w in range(len(pos)):
        cnf.append([myvpool.id((0, 0, w, 0))])

    for w in range(len(neg)):
        cnf.append([myvpool.id((1, 0, w, 0))])


#Si une exécution existe où une lettre l d’un mot w mène d’un ́etat q0 à un ́etat q1, 
#il existe une transition correspondant à cette lettre menant de q0 à q1
    for w in range(len(pos)):
        for l in range(len(pos[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    cnf.append([-myvpool.id((0, q0, w, l)), -myvpool.id((0, q1, w, l+1)), myvpool.id((q0, q1, pos[w][l]))])

    for w in range(len(neg)):
        for l in range(len(neg[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    cnf.append([-myvpool.id((1, q0, w, l)), -myvpool.id((1, q1, w, l+1)), myvpool.id((q0, q1, neg[w][l]))])

#Si une exécution existe menant à un état q0 avec une lettre l-1, et il existe une transition 
# commençant à q0 de lettre $l$ menant vers un état q1, alors il existe alors une exécution 
# menant à l'état q1 de lettre l

    for w in range(len(pos)):
        for l in range(len(pos[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    cnf.append([-myvpool.id((0, q0, w, l)), myvpool.id((0, q1, w, l+1)), -myvpool.id((q0, q1, pos[w][l]))])

    for w in range(len(neg)):
        for l in range(len(neg[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    cnf.append([-myvpool.id((1, q0, w, l)), myvpool.id((1, q1, w, l+1)), -myvpool.id((q0, q1, neg[w][l]))])

#Si une exécution n’existe pas pour une lettre l d’un mot w pour tous les ́etats q0 (c’est à dire, il
#n’existe pas de transition de lettre w[l-1] pour l’état précédent), il n’existe pas d’exécution pour la
#lettre l+1 du même mot.

    for w in range(len(pos)):
        for l in range(len(pos[w])):
                 
            for q1 in range(k):
                d = [-myvpool.id((0, q1, w, l+1))] 
                for q0 in range(k):
                    d.append(myvpool.id((0, q0, w, l)))
                cnf.append(d)

    for w in range(len(neg)):
        for l in range(len(neg[w])):
                 
            for q1 in range(k):
                d = [-myvpool.id((1, q1, w, l+1))] 
                for q0 in range(k):
                    d.append(myvpool.id((1, q0, w, l)))
                cnf.append(d)

#Au plus une transition par indice de chaîne de caractère de P et N:
    for l in alphabet:
        for q0 in range(k):
            for q1 in range(k):
                for q2 in range(k):
                    if q1 != q2:
                        cnf.append([-myvpool.id((q0, q1, l)), -myvpool.id((q0, q2, l))])


    for l in alphabet:
            for q0 in range(k):
                for q1 in range(k):
                    for q2 in range(k):
                        if q1 != q2:
                            cnf.append([-myvpool.id((q1, q0, l)), -myvpool.id((q2, q0, l))])


#L’état final d’une exécution d’un mot de P est un ́etat acceptant:
    for w in range(len(pos)):
        for q in range(k):
            cnf.append([-myvpool.id((0, q, w, len(pos[w]))), myvpool.id((q))])


#L’état final d’une exécution d’un mot de N est un ́etat non acceptant:         
    for w in range(len(neg)):
        for q in range(k):
            cnf.append([-myvpool.id((1, q, w, len(neg[w]))), -myvpool.id((q))])


    sol = Minisat22()
    sol.append_formula(cnf.clauses)
    solution = sol.solve()
    model = sol.get_model()
    
    if(solution):
        #crée l'automate

        initial_state = 'q0'

        input_symbols = set()
        for l in alphabet:
            input_symbols.add(l)
        

        states = set()
        for etat in range(k):
            states.add("q"+str(etat))


        final_states = set()
        for q in range(k):
            if myvpool.id((q)) in model:
                final_states.add("q"+str(q))


        transitions = {}

        for i in range(k):
            transitions["q"+str(i)] = {}

        for q0 in range(k):
            for q1 in range(k):
                for l in alphabet:
                    if myvpool.id((q0, q1, l)) in model:
                        transitions["q"+str(q0)] = {l : "q"+str(q1)} if "q"+str(q0) not in transitions.keys() else transitions["q"+str(q0)] | {l : "q"+str(q1)}

    
        dfa = DFA(states=states, 
                  input_symbols=input_symbols, 
                  transitions=transitions, 
                  initial_state=initial_state, 
                  final_states=final_states, 
                  allow_partial=True)
        return dfa
    
    else:
        return None
    

# Q6
def gen_autcard(alphabet: str, pos: list[str], neg: list[str], k: int, ell: int) -> DFA:
    myvpool = IDPool() 
    cnf = CNF() 

    
#Chaque lettre d’un mot w de P correspond à au moins un état:
    for w in range(len(pos)):
        for l in range(len(pos[w])):
            d = []
            for q in range(k):
                d.append(myvpool.id((0, q, w, l+1)))
            cnf.append(d)


#Chaque lettre d’un mot w de P et N correspond à au plus un état:
    for w in range(len(pos)):
        for l in range(len(pos[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    if q0 != q1:
                        cnf.append([-myvpool.id((0, q0, w, l+1)), -myvpool.id((0, q1, w, l+1))])
            
    for w in range(len(neg)):
        for l in range(len(neg[w])):
            for q0 in range(k):
                for q1 in range(k):
                    if q0 != q1:
                        cnf.append([-myvpool.id((1, q0, w, l+1)), -myvpool.id((1, q1, w, l+1))])

#L'état initial est toujours l'état q0:
    for w in range(len(pos)):
        cnf.append([myvpool.id((0, 0, w, 0))])

    for w in range(len(neg)):
        cnf.append([myvpool.id((1, 0, w, 0))])


#Si une exécution existe où une lettre l d’un mot w mène d’un ́etat q0 à un ́etat q1, 
#il existe une transition correspondant à cette lettre menant de q0 à q1
    for w in range(len(pos)):
        for l in range(len(pos[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    cnf.append([-myvpool.id((0, q0, w, l)), -myvpool.id((0, q1, w, l+1)), myvpool.id((q0, q1, pos[w][l]))])

    for w in range(len(neg)):
        for l in range(len(neg[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    cnf.append([-myvpool.id((1, q0, w, l)), -myvpool.id((1, q1, w, l+1)), myvpool.id((q0, q1, neg[w][l]))])

#Si une exécution existe menant à un état q0 avec une lettre l-1, et il existe une transition 
# commençant à q0 de lettre $l$ menant vers un état q1, alors il existe alors une exécution 
# menant à l'état q1 de lettre l

    for w in range(len(pos)):
        for l in range(len(pos[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    cnf.append([-myvpool.id((0, q0, w, l)), myvpool.id((0, q1, w, l+1)), -myvpool.id((q0, q1, pos[w][l]))])

    for w in range(len(neg)):
        for l in range(len(neg[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    cnf.append([-myvpool.id((1, q0, w, l)), myvpool.id((1, q1, w, l+1)), -myvpool.id((q0, q1, neg[w][l]))])

#Si une exécution n’existe pas pour une lettre l d’un mot w pour tous les ́etats q0 (c’est à dire, il
#n’existe pas de transition de lettre w[l-1] pour l’état précédent), il n’existe pas d’exécution pour la
#lettre l+1 du même mot.

    for w in range(len(pos)):
        for l in range(len(pos[w])):
                 
            for q1 in range(k):
                d = [-myvpool.id((0, q1, w, l+1))] 
                for q0 in range(k):
                    d.append(myvpool.id((0, q0, w, l)))
                cnf.append(d)

    for w in range(len(neg)):
        for l in range(len(neg[w])):
                 
            for q1 in range(k):
                d = [-myvpool.id((1, q1, w, l+1))] 
                for q0 in range(k):
                    d.append(myvpool.id((1, q0, w, l)))
                cnf.append(d)

#Au plus une transition par indice de chaîne de caractère de P et N:
    for l in alphabet:
        for q0 in range(k):
            for q1 in range(k):
                for q2 in range(k):
                    if q1 != q2:
                        cnf.append([-myvpool.id((q0, q1, l)), -myvpool.id((q0, q2, l))])


#L’état final d’une exécution d’un mot de P est un ́etat acceptant:
    for w in range(len(pos)):
        for q in range(k):
            cnf.append([-myvpool.id((0, q, w, len(pos[w]))), myvpool.id((q))])


#L’état final d’une exécution d’un mot de N est un ́etat non acceptant:         
    for w in range(len(neg)):
        for q in range(k):
            cnf.append([-myvpool.id((1, q, w, len(neg[w]))), -myvpool.id((q))])

    lits = []
    for q in range(k):
        lits.append(myvpool.id((q)))

    cnf.extend(CardEnc.atmost(lits, ell, vpool=myvpool, encoding=EncType.seqcounter))
    sol = Minisat22()
    sol.append_formula(cnf.clauses)
    solution = sol.solve()
    model = sol.get_model()
    
    if(solution):
        #crée l'automate

        initial_state = 'q0'

        input_symbols = set()
        for l in alphabet:
            input_symbols.add(l)
        

        states = set()
        for etat in range(k):
            states.add("q"+str(etat))


        final_states = set()
        for q in range(k):
            if myvpool.id((q)) in model:
                final_states.add("q"+str(q))


        transitions = {}

        for i in range(k):
            transitions["q"+str(i)] = {}

        for q0 in range(k):
            for q1 in range(k):
                for l in alphabet:
                    if myvpool.id((q0, q1, l)) in model:
                        transitions["q"+str(q0)] = {l : "q"+str(q1)} if "q"+str(q0) not in transitions.keys() else transitions["q"+str(q0)] | {l : "q"+str(q1)}


        dfa = DFA(states=states, 
                  input_symbols=input_symbols, 
                  transitions=transitions, 
                  initial_state=initial_state, 
                  final_states=final_states, 
                  allow_partial=True)
        return dfa
    
    else:
        return None

# Q7
def gen_autn(alphabet: str, pos: list[str], neg: list[str], k: int) -> NFA:
    myvpool = IDPool() 
    cnf = CNF() 

    
#Chaque lettre d’un mot w de P correspond à au moins un état:
    for w in range(len(pos)):
        for l in range(len(pos[w])):
            d = []
            for q in range(k):
                d.append(myvpool.id((0, q, w, l+1)))
            cnf.append(d)


#L'état initial est toujours l'état q0:
    for w in range(len(pos)):
        cnf.append([myvpool.id((0, 0, w, 0))])

    for w in range(len(neg)):
        cnf.append([myvpool.id((1, 0, w, 0))])


#Si une exécution existe où une lettre l d’un mot w mène d’un ́etat q0 à un ́etat q1, 
#il existe une transition correspondant à cette lettre menant de q0 à q1
    for w in range(len(pos)):
        for l in range(len(pos[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    cnf.append([-myvpool.id((0, q0, w, l)), -myvpool.id((0, q1, w, l+1)), myvpool.id((q0, q1, pos[w][l]))])

    for w in range(len(neg)):
        for l in range(len(neg[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    cnf.append([-myvpool.id((1, q0, w, l)), -myvpool.id((1, q1, w, l+1)), myvpool.id((q0, q1, neg[w][l]))])

#Si une exécution existe menant à un état q0 avec une lettre l-1, et il existe une transition 
# commençant à q0 de lettre l menant vers un état q1, alors il existe alors une exécution 
# menant à l'état q1 de lettre l

    for w in range(len(pos)):
        for l in range(len(pos[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    cnf.append([-myvpool.id((0, q0, w, l)), myvpool.id((0, q1, w, l+1)), -myvpool.id((q0, q1, pos[w][l]))])

    for w in range(len(neg)):
        for l in range(len(neg[w])):     
            for q0 in range(k):
                for q1 in range(k):
                    cnf.append([-myvpool.id((1, q0, w, l)), myvpool.id((1, q1, w, l+1)), -myvpool.id((q0, q1, neg[w][l]))])

#Si une exécution n’existe pas pour une lettre l d’un mot w pour tous les ́etats q0 (c’est à dire, il
#n’existe pas de transition de lettre w[l-1] pour l’état précédent), il n’existe pas d’exécution pour la
#lettre l+1 du même mot.

    for w in range(len(pos)):
        for l in range(len(pos[w])):
            for q1 in range(k):
                d = [-myvpool.id((0, q1, w, l+1))] 
                for q0 in range(k):
                    d.append(myvpool.id((0, q0, w, l)))
                cnf.append(d)

    for w in range(len(neg)):
        for l in range(len(neg[w])):
            for q1 in range(k):
                d = [-myvpool.id((1, q1, w, l+1))] 
                for q0 in range(k):
                    d.append(myvpool.id((1, q0, w, l)))
                cnf.append(d)


    
#Si plusieurs exécutions arrivent à des ́etats finaux différents, au moins un de ces états est acceptant:
    def combinations(iterable, r):
        """
        Implementation prise de la librairie itertools
        """
        # combinations('ABCD', 2) --> AB AC AD BC BD CD
        # combinations(range(4), 3) --> 012 013 023 123
        pool = tuple(iterable)
        n = len(pool)
        if r > n:
            return
        indices = list(range(r))
        yield tuple(pool[i] for i in indices)
        while True:
            for i in reversed(range(r)):
                if indices[i] != i + n - r:
                    break
            else:
                return
            indices[i] += 1
            for j in range(i+1, r):
                indices[j] = indices[j-1] + 1
            yield tuple(pool[i] for i in indices)
        
    def comb(it):
        l = [i for i in range(it)]
        end = []
        for i in range(it+1):
            l2 = combinations(l, i)
            for c in l2:
                end.append(c)
        return end
    

    combi = comb(k)
    rev_combi = [i for i in combi]
    rev_combi.reverse()
    for w in range(len(pos)):
        for i in range(len(combi)):
            d = []
            for q1 in combi[i]:
                d.append(-myvpool.id((0, q1, w, len(pos[w]))))
                d.append(myvpool.id((q1)))
            for q2 in rev_combi[i]:
                d.append(myvpool.id((0, q2, w, len(pos[w]))))   
            cnf.append(d)


#L’état final d’une exécution d’un mot de N est un ́etat non acceptant:  
           
    for w in range(len(neg)):
        for q in range(k):
            cnf.append([-myvpool.id((1, q, w, len(neg[w]))), -myvpool.id((q))])


    
    sol = Minisat22()
    sol.append_formula(cnf.clauses)
    solution = sol.solve()
    model = sol.get_model()
    
    if(solution):
        #crée l'automate

        initial_state = 'q0'

        input_symbols = set()
        for l in alphabet:
            input_symbols.add(l)
        

        states = set()
        for etat in range(k):
            states.add("q"+str(etat))


        final_states = set()
        for q in range(k):
            if myvpool.id((q)) in model:
                final_states.add("q"+str(q))


        transitions = {}

        for i in range(k):
            transitions["q"+str(i)] = {}

        for q0 in range(k):
            for q1 in range(k):
                for l in alphabet:
                    if myvpool.id((q0, q1, l)) in model: 
                        if l not in transitions["q"+str(q0)].keys():
                            transitions["q"+str(q0)] |= {l : {"q"+str(q1)}}  
                        else: 
                            transitions["q"+str(q0)][l].add("q"+str(q1))

        nfa = NFA(states=states, 
                  input_symbols=input_symbols, 
                  transitions=transitions, 
                  initial_state=initial_state, 
                  final_states=final_states)
        return nfa
    
    else:
        return None

def main():
    test_aut()
    test_minaut()
    test_autc()
    test_autr()
    test_autcard()
    test_autn()

if __name__ == '__main__':
    main()
