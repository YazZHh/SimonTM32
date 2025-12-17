# SimonTM32

### Description du projet

Le projet s'est orienté sur un jeu du Simon, qui consiste à répéter sans erreurs une séquence de leds à l'aide des interrupteurs. <br><br>
L'utlisateur final n'a qu'à brancher la carte à une source de courant et le jeu se lance. Pour démarrer une partie il suffit d'appuyer sur le bouton USER de la carte STM32 (et non la carte fille).
Les leds du groupe de leds vont s'allumer dans un ordre aléatoire, une fois la séquence finie, l'utilisateur doit répéter cette séquence de leds sans erreurs, au risque d'un Game Over.
À chaque tour, une led en plus est rajoutée dans la séquence, la partie s'arrête lorsque le joueur perd, ou qu'il arrive au maximum de la taille de la séquence (longueur de base : 50, assez improbable d'y arriver). <br><br>
Une fois la partie finie (et donc un Game Over), le groupe de leds clignotera, et le buzzer produira un son grave indiquant la fin de la partie. Après cette petite animation et une pause d'une seconde, on revient à l'état de départ : il ne suffit plus que de presser le bouton USER pour commencer une seconde partie. <br><br>
Le jeu peut se jouer sans écran, mais un affichage a été réalisé, que l'on peut visualiser avec GTKTerm. L'affichage nous indique notamment à quel tour on est, affiche si le tour a été réussi ou un Game Over le cas échéant.

### Description du travail réalisé

Tout a été réalisé : la mécanique du jeu, le buzzer et le terminal. Tout fonctionne comme il le devrait. Le paragraphe au dessus explique comment ont été utilisés buzzer et terminal.

### Explication des points importants

La partie commence d'abord par prendre une graine pour la génération aléatoire de la séquence de leds et ensuite la boucle du jeu commence.
La boucle du jeu commence par afficher la séquence actuelle de leds avec une led en plus, une fois fini, c'est au tour de l'utilisateur d'entrer dans le bon ordre la séquence de leds qu'il vient de voir. <br><br>
Justement : les entrées utilisateur, lorsqu'il s'agit du tour de celui-ci, ont été gérées avec les interruptions : dans le corps de la boucle `while (is_user_turn && user_input_index < current_level_length)` (ligne 448), on ne retrouve qu'un `if` dont la condition devient vraie avec les interruptions engendrées par les interrupteurs (fonctions exti3_isr, exti4_isr et exti5_isr, ligne 353). <br><br>
Il avait été tenté précédemment de directement appeler la fonction `check_user_input` lors des interruptions exti, engendrées lorsque c'est le tour de l'utilisateur et qu'il actionne un interrupteur.
Or cela nous posait problème puisqu'il n'était pas possible de faire attendre le processus, le temps que l'utilisateur remette l'interrupteur en position basse. La vérification de l'input utilisateur se fait donc dans la boucle while, les interruptions ne servent donc qu'a récupérer le numéro de l'interrupteur actioné par l'utilisateur. <br>
Lorsqu'un interrupteur est actionné, les interruptions sont désactivées tant que l'utilisateur ne le remet pas en position basse pour éviter que le choix d'interrupteur interfère avec les suivants. 

### Pour aller plus loin

Honnêtement, le projet est déjà bien complet : le jeu de base et sa mécanique étaient bien évidemment indispensables, mais on a en plus rajouté le buzzer et un affichage user-friendly dans le terminal.
On aurait peut-être pu rajouter avec le potentiomètre, une gestion du volume du son produit par le buzzer ou une gestion de la difficulté (leds s'affichant plus ou moins vite lors de l'affichage de la séquence que l'utilisateur devra répéter), si l'on avait une semaine supplémentaire. Une utilisation des leds hors du bloc de leds aurait aussi pu être envisagée.