1. Ecrire un algorithme permettant de trier un tableau en utilisant un tas
a. definer les structures utilisées
b. calculer la complexité

2. Soit une liste de n elements different a inserer dans un arbre avl vide. 
donner un algorithme permettant d'attiendre cet objectif avec une complexite de n log n sans passer par les rotations

3. supposons qu'on ne va plus travailler avec le champ balance des arbres AVL
a. redefinir la function reequilibrer et calculer sa complexité
b. redefinir la function d'insertion et calculer sa complexité

Ex1. 
1. b1x = bx - 1 - max(0, by)
b1y = by - 1 si b1x >= 0 
b1y = bx - 2 + min(0, by) si b1x < 0

2. ecrire une function permettant de supprimer une clé d'un arbre AVL et derminer sa complexité

-
Soit A un arbre binaire de recherche sur un ensemble de clés E. soit e appartient a E et x le noeud de A portant la Valeur e. Onc cherche a construire a partir des elements de A un arbre binaire de recherche dont la racine est x. Exemple, pour l'arbre binaire de recherche suivant, on veut 16 soit sa racine: 

      18
     / \
    10  24
   / \    \
  7  14    30
     / \
    12  16

1. En utilisant des fonctions qu'on a deja vues en cours, proposer une fonction Enraciner permettant de retourner un arbre dont la racine est modfié par une valeur e. 

2. Etudier la complexité de la focntion enraciner
3. Faites une trace d'execution illustrant les differentes etapes sur l'arbre de recherche ci-dessus

Ex2:
En utilisant un tas, donner un algorithme a complexité O(n log k) qui fusionne k listes triées pour produire une liste triée unique a n elements. illustrer votre algorithme par un exemple.

Ex3:
Ecrire une fonction ModifPriorité permettant de changer la priorité d'un element dans un tas min 
Illustrer votr efonction par un exemple.

---
other exercices i found: 
2. afin de pourvoir calculer le rang d'un noeud d'un AVL, apporter les modifications nécessaires a:
- la structure d'un AVL
- les fonctions de rotation 
- les fonction de suppression et d'ajout

3. ecrire la fonction permettant de calculer le rang d'un noeud et calculer sa complexité

--- (not mid term, this finals)
tad d-aire ressemble a un tas binaire. toutefois, chaque noeud non feulle dispose de d fils au lieu de 2. 
1. costruire un tas-max (structure arborescente) a partir des entire suivants: 50, 15, 10, 12, 20, 5, 2,4, 1,  8. 
2. quelle est la hauteur d'un tas d-aire a n elements? 
3. comment pourrait on definer le type abstarit tas d-aire en utilisant un tableau ?
4. ecrire la function Pere (int i, Tas T) retournatn l'indice du pere d'un entire se trouvant a l'indice i.
5. ecrire la focntion inserer un entire dans un tas d-aire , donner sa complexité. 
6. Ecrire la function Extraire_Max permettant d'extraire (retourner et supprimer) la Valeur maximale d'un tas d-aire. Donner sa complexité
7. Ecrire la function AugmenterCle(Tas T, int i) permettant d'incrementer la Valeur de l'entier se trouvant a l'indice i du tas d-aire T. Donner sa complexité
