class HuffmanTree:
    """Classe représentant un arbre binaire"""

    def __init__(self, freq, char=None, left=None, right=None):
        """
        :param freq: le score du nœud
        :param char: le symbole qui lui est associé
        :param left: le fils gauche du nœud
        :param right: le fils droit du nœud
        """
        self.freq = freq
        self.char = char
        self.left = left
        self.right = right

    def frequence(self): # return la frequence de la lettre
        return self.freq

    def charactere(self): #return la lettre
        return self.char

    def gauche(self): #return l'enfant gauche
        return self.left

    def droite(self): #return l'enfant droit
        return self.right




def code_binaire(tree, lettre, way):
    """
    :param tree: un arbre de huffmantree
    :param lettre: un charactere
    :param way: un string vide
    :return: True
    """
    global w
    if type(tree) == tuple: #cas de base
        if tree[0] == lettre:
            w = way
            return True

    else:
        way += "0"
        if code_binaire(tree.gauche(), lettre, way):
            return True
        way = way[:-1]
        way += "1"
        if code_binaire(tree.droite(), lettre, way):
            return True
        way = way[:-1]



def get_frequencies(text):
    """
    :param text: un str qu'on veut compresser
    :return: une liste de tuples qui contiennent un caractère en premier position et
    sa frequence d'apparition dans text en second
    """
    fichier = open(text)
    liste_char = []
    freq_list = []

    for lignes in fichier: # crée une liste contenant tous les characteres du fichier
        for lettres in lignes:
            if lettres not in liste_char:
                liste_char.append(lettres)

    a = 0
    n = 0

    while n < len(liste_char): # crée une liste de tuple contenant le charactere et sa frequence
        fichier = open(text)
        for lignes in fichier:
            for lettres in lignes:
                if lettres == liste_char[n]:
                    a += 1

        freq_list.append((liste_char[n], a))
        a = 0
        n += 1

    n = 0

    for i in freq_list: # trie freq_list en fonction de la frequence du plus petit au plus grand
        while n < len(freq_list)-1:
            if freq_list[n][1] > freq_list[n + 1][1]:
                freq_list[n+1], freq_list[n] = freq_list[n], freq_list[n+1]
            n += 1
        n = 0

    return freq_list


def build_huffman_tree(freq_list):
    """
    :param freq_list: la liste des fréquences
    :return: une instance de HuffmanTree (l'arbre de huffman que vous avez construit)
    """
    while len(freq_list) > 1: #crée l'arbre de Huffmantree
        if type(freq_list[0]) == tuple and type(freq_list[1]) == tuple:
            pere = freq_list[0][1] + freq_list[1][1] # contient la somme des freequence
            freq_list.append(HuffmanTree(pere, freq_list[0][0], freq_list[0], freq_list[1])) #crée la racine suivante
            del freq_list[0]
            del freq_list[0]

        elif type(freq_list[0]) == tuple and type(freq_list[1]) != tuple:
            pere = freq_list[0][1] + freq_list[1].frequence()
            freq_list.append(HuffmanTree(pere, freq_list[0][0], freq_list[0], freq_list[1]))
            del freq_list[0]
            del freq_list[0]

        elif type(freq_list[0]) != tuple and type(freq_list[1]) != tuple:
            pere = freq_list[0].frequence() + freq_list[1].frequence()
            freq_list.append(HuffmanTree(pere, freq_list[0], freq_list[0], freq_list[1]))
            del freq_list[0]
            del freq_list[0]

    return freq_list[0]



def convert_bin_string_to_bytes(compressed_text):
    """
    :param compressed_text: str composé uniquement de "0" et "1"
    :return: bytes
    """
    padding = len(compressed_text) % 8
    if padding != 0:
        padding = 8 - padding

    byte_list = list()
    compressed_text += "0" * padding
    for i in range(0, len(compressed_text), 8):
        byte = compressed_text[i:i + 8]
        byte_list.append(int(byte, 2))
    return bytes(byte_list)


def compress(huffman_tree, text):
    """
    :param huffman_tree: un arbre de huffman pouvant servir à compresser text
    :param text: le texte à compresser
    :return: un objet de type bytes, résultant de la compression
    """
    f = open(text)
    bits = []
    for i in f: #crée une liste de bytes du text compressé
        for n in i: # parcourt chaque element d'une ligne
            code_binaire(huffman_tree, n, "") #crée un string binaire
            bits.append(convert_bin_string_to_bytes(w)) #ajoute dans la liste la conversion binaire en bytes

    return bits


def convert_bytes_to_bin_string(compressed_binary):
    """
    :param compressed_binary: un objet de type bytes
    :return: str composé uniquement de "0" et "1"
    """
    compressed_text = ""
    for b in compressed_binary:
        compressed_text += f"{b:08b}"
    return compressed_text


def decompress(huffman_tree, compressed_binary):
    """
    :param huffman_tree: l'arbre de huffman correspondant au texte original
    :param compressed_binary: le texte compressé sous forme de bytes
    :return: un objet de type str qui, si tout se passe bien, devrait correspondre au texte original.
    """
    text = ""

    for bytess in compressed_binary:

        a = convert_bytes_to_bin_string(bytess) #contient la conversion bytes en binaire
        c = 0
        b = huffman_tree

        for i in a:

            if type(b) == tuple and c != 1: #assigne a text le charactere recherché
                text += b[0]
                c = 1
            elif type(b) != tuple: #descend l'arbre
                if i == '0':
                    b = b.gauche()
                elif i == '1':
                    b = b.droite()

    return text


def print_huffman_tree(huffman_tree, space):
    """
    :param huffman_tree: un objet de type HuffmanTree
    :param space : un entier(distance entre pére et enfant)
    :return: None
    """

    if type(huffman_tree) == tuple: #cas base
        space += 10
        for i in range(10, space):
            print(end=" ")
        print(huffman_tree)
        return

    space += 10
    print_huffman_tree(huffman_tree.droite(),space) #affiche l'enfant de droit

    for i in range(10, space):
        print(end=" ")
    print(huffman_tree.frequence()) #affiche le pére
    print_huffman_tree(huffman_tree.gauche(), space) #affiche de l'enfant de gauche









