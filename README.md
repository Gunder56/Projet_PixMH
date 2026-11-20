# PixMH

![Status](https://img.shields.io/badge/status-en%20d%C3%A9veloppement-orange)
![Language](https://img.shields.io/badge/language-C%2B%2B-blue)
![Framework](https://img.shields.io/badge/framework-SFML-8A2BE2)

> Un jeu indépendant 2D en pixel art, centré sur la chasse de monstres, la progression du joueur et l’exploration d’un monde dark fantasy.

## À propos
PixMH est un projet de jeu indé inspiré de Monster Hunter. Le joueur part en expédition dans différentes zones, affronte des créatures puissantes, collecte des ressources et améliore son équipement dans un hub central.

L’idée est de proposer une expérience simple à comprendre, mais marquante par son ambiance, sa progression et sa boucle de chasse.

## Le cœur du jeu
- Explorer des zones dangereuses
- Affronter des monstres et de gros monstres
- Récupérer du butin après les combats
- Retourner au hub pour fabriquer et améliorer son équipement
- Repartir en chasse avec de meilleures armes et armures

## Univers et ambiance
- Dark fantasy / médiéval
- Inspiration anime
- Monster Hunter-like
- Pixel art 2D

## Fonctionnalités prévues
### Chasse
- Chasser des monstres et des gros monstres
- Récupérer du loot à la mort des monstres
- Obtenir du loot lors de leur fuite

### Exploration
- Explorer des zones de chasse
- Trouver des ressources naturelles
- Faire apparaître des monstres selon la zone
- Découvrir des tanières de monstres
  - Œufs de monstres
  - Possibilité de monstres en défense

### Carte Tiled
La carte de test est chargée depuis `assets/maps/mapTest1.tmx`.
Le chargeur actuel prend en charge les cartes orthogonales finies de Tiled avec :
- un tileset externe `.tsx`,
- une image de tileset,
- des couches de tuiles encodées en CSV.

Les couches sont dessinées dans l'ordre défini dans Tiled. Pour conserver le
chargement actuel, garde les tuiles en 16x16 et exporte la carte en format
`CSV (non compressé)`. Les fichiers `.tmx`, `.tsx` et les images doivent
conserver leurs chemins relatifs.

Les prochaines extensions utiles sont une couche d'objets `collisions` avec
des rectangles, une couche `spawns` pour le joueur et les monstres, puis une
caméra qui suit le joueur lorsque la carte dépasse la taille de l'écran.

### Hub
- Forgeron pour armes et armures
- Amélioration d’équipement
- Vendeurs
  - Équipements
  - Ressources diverses
- Maison du joueur
  - Gestion de l’équipement
  - Gestion de l’inventaire

## Technologie
- Langage : C++
- Bibliothèque : SFML

## Contrôles
> déplacement avec z/q/s/d
> roulade avec espace
> attaque avec clic gauche
> viser distance avec clic droit
> inventaire avec i
> menu avec echap
> map avec tab ou m (en plus de la map affichée sur le haut droit de l'UI)

## État du projet
Le projet est encore en développement. La priorité actuelle est de poser une base jouable solide avant la date cible du 26 décembre.

## Roadmap
- Base du joueur
- Déplacement et animation
- Première zone de chasse
- Premier ennemi
- Système de loot
- Hub jouable
- Interface d’inventaire et d’équipement

## Installation / lancement
> À compléter avec les prérequis, la compilation et le lancement du jeu.

## Notes
Ce dépôt sert de base de conception et d’itération pour construire un futur jeu indé centré sur la chasse, la progression et l’exploration.
