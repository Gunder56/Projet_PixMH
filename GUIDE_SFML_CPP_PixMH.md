# Guide SFML + C++ pour PixMH

Ce document sert de base d’apprentissage pour développer **PixMH** avec **C++17** et **SFML 2.6.1**.
Il est pensé pour être lu en parallèle du projet, avec des explications simples, des exemples concrets, et une progression logique pour construire le jeu étape par étape.

---

## Sommaire

1. [Objectif du guide](#objectif-du-guide)
2. [Ce que tu dois comprendre avant de commencer](#ce-que-tu-dois-comprendre-avant-de-commencer)
3. [SFML en une phrase](#sfml-en-une-phrase)
4. [Installer et vérifier SFML avec CMake](#installer-et-vérifier-sfml-avec-cmake)
5. [Les bases de C++ utiles pour un jeu](#les-bases-de-c-utiles-pour-un-jeu)
6. [La boucle principale d’un jeu](#la-boucle-principale-dun-jeu)
7. [Fenêtre, événements et rendu](#fenêtre-événements-et-rendu)
8. [Le dessin 2D](#le-dessin-2d)
9. [Textures, sprites et images](#textures-sprites-et-images)
10. [Gestion du temps et des FPS](#gestion-du-temps-et-des-fps)
11. [Input clavier/souris](#input-claviersouris)
12. [Organisation du projet](#organisation-du-projet)
13. [Architecture recommandée pour PixMH](#architecture-recommandée-pour-pixmh)
14. [Joueur, mouvement et caméra](#joueur-mouvement-et-caméra)
15. [Tilemaps et zones de jeu](#tilemaps-et-zones-de-jeu)
16. [Collisions](#collisions)
17. [Animation 2D](#animation-2d)
18. [Textes, UI et HUD](#textes-ui-et-hud)
19. [Audio](#audio)
20. [Menus et scènes](#menus-et-scènes)
21. [Inventaire, loot et équipements](#inventaire-loot-et-équipements)
22. [Sauvegarde et chargement](#sauvegarde-et-chargement)
23. [Conseils de code C++ pour un vrai projet](#conseils-de-code-c-pour-un-vrai-projet)
24. [Plan d’apprentissage conseillé](#plan-dapprentissage-conseillé)
25. [Erreurs fréquentes](#erreurs-fréquentes)
26. [Checklist pour PixMH](#checklist-pour-pixmh)

---

## Objectif du guide

Le but est de t’aider à :
- comprendre SFML sans te perdre dans la théorie,
- écrire du C++ propre pour un jeu,
- construire PixMH par petites étapes,
- éviter les erreurs classiques au début,
- avoir une base technique réutilisable sur tout le projet.

Ce guide ne remplace pas la documentation officielle, mais il te donne une direction claire et adaptée à ton jeu.

---

## Ce que tu dois comprendre avant de commencer

Avant de faire un jeu 2D, tu dois maîtriser 4 idées :

1. **Un jeu tourne en boucle**
   - on lit les entrées,
   - on met à jour l’état du jeu,
   - on dessine l’écran.

2. **Le jeu est composé d’objets**
   - joueur,
   - monstres,
   - items,
   - interface,
   - zones,
   - menus.

3. **Le temps doit être géré proprement**
   - le jeu ne doit pas dépendre directement de la vitesse du PC.

4. **Le projet doit rester modulaire**
   - évite d’écrire tout dans `main.cpp`.

---

## SFML en une phrase

**SFML** est une bibliothèque C++ simple pour créer des jeux 2D et gérer :
- les fenêtres,
- les événements,
- le rendu,
- le son,
- le temps,
- l’input,
- les ressources.

Elle est très adaptée pour un projet comme **PixMH**.

---

## Installer et vérifier SFML avec CMake

### Ce que tu as déjà
Dans ton projet, SFML 2.6.1 est installé dans `C:\SFML` :
- les headers sont dans `C:\SFML\include`,
- les bibliothèques sont dans `C:\SFML\lib`,
- les DLL nécessaires sont copiées dans le dossier de sortie (`build`).

Le projet utilise CMake avec MinGW. Le fichier `CMakeLists.txt` configure notamment :

```cmake
set(SFML_DIR "C:/SFML/lib/cmake/SFML")
find_package(SFML 2.6 COMPONENTS graphics window system audio REQUIRED)
include_directories("C:/SFML/include")
```

Le chemin utilisé dans CMake contient des `/`, même sous Windows.

Les bibliothèques liées par PixMH sont :
- `sfml-graphics.lib`
- `sfml-window.lib`
- `sfml-system.lib`
- `sfml-audio.lib`

Les DLL correspondantes doivent être accessibles à côté de l’exécutable au moment du lancement.

### Vérification rapide
Si ce code compile, SFML est utilisable :

```cpp
#include <SFML/Graphics.hpp>

int main()
{
	// SFML 2.6 : VideoMode accepte directement la largeur et la hauteur.
	sf::RenderWindow window(sf::VideoMode(800, 600), "PixMH");

	while (window.isOpen())
	{
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed)
				window.close();

			// Exemple : fermer avec Echap
			if (event.type == sf::Event::KeyPressed)
			{
				if (event.key.code == sf::Keyboard::Escape)
					window.close();
			}
		}

		window.clear(sf::Color::Black);
		window.display();
	}
	return 0;
}
```

> Ce guide cible précisément SFML 2.6.1. Les exemples utilisent donc l’API SFML 2, notamment `sf::Event event` et `window.pollEvent(event)`.

---

## Les bases de C++ utiles pour un jeu

### 1. Variables

```cpp
int vie = 100;
float vitesse = 120.0f;
bool estVivant = true;
```

### 2. Conditions

```cpp
if (vie <= 0)
{
	estVivant = false;
}
```

### 3. Boucles

```cpp
for (int i = 0; i < 10; ++i)
{
}

while (estVivant)
{
}
```

### 4. Fonctions

```cpp
void prendreDegats(int degats)
{
	vie -= degats;
}
```

### 5. Classes

Une classe te permet de représenter un objet du jeu.

```cpp
class Joueur
{
public:
	void update(float dt);
	void render(sf::RenderWindow& window);

private:
	sf::Vector2f position;
	int vie = 100;
};
```

### 6. `const`

Utilise `const` pour protéger les valeurs qui ne doivent pas changer.

```cpp
const float vitesseMax = 200.0f;
```

### 7. Références

Très utile pour éviter les copies inutiles.

```cpp
void render(sf::RenderWindow& window);
```

---

## La boucle principale d’un jeu

La structure de base d’un jeu est toujours proche de ça :

```cpp
while (window.isOpen())
{
	lireLesEvenements();
	mettreAJourLeJeu();
	dessinerLeJeu();
}
```

### Les 3 phases

#### 1. Input / événements
On détecte les touches, clics, fermeture de fenêtre.

#### 2. Update
On fait bouger le joueur, les monstres, les animations, les timers.

#### 3. Render
On dessine tout à l’écran.

---

## Fenêtre, événements et rendu

### Créer une fenêtre

```cpp
// SFML 2.6 : VideoMode avec largeur, hauteur et titre.
sf::RenderWindow window(sf::VideoMode(1280, 720), "PixMH");
```

### Boucle d’événements

```cpp
// SFML 2.6 : pollEvent() remplit un objet sf::Event.
sf::Event event;
while (window.pollEvent(event))
{
	if (event.type == sf::Event::Closed)
		window.close();
}
```

### Nettoyer et afficher

```cpp
window.clear(sf::Color(30, 30, 30));
// dessin
window.display();
```

### Règle importante
Toujours faire dans cet ordre :
1. poll des événements,
2. update,
3. clear,
4. draw,
5. display.

---

## Le dessin 2D

SFML permet de dessiner plusieurs types de choses :
- formes simples,
- sprites,
- textes,
- vues/caméras,
- interfaces.

### Exemple avec une forme

```cpp
sf::CircleShape player(20.f);
player.setFillColor(sf::Color::Green);
player.setPosition(100.f, 100.f);
window.draw(player);
```

Les formes sont utiles pour prototyper avant de brancher les vraies textures.

---

## Textures, sprites et images

### Concept
- **Texture** : image chargée en mémoire GPU.
- **Sprite** : objet qui affiche une texture.

### Exemple

```cpp
sf::Texture texture;
if (!texture.loadFromFile("assets/player.png"))
{
	return -1;
}

sf::Sprite sprite(texture);
sprite.setPosition(200.f, 150.f);
window.draw(sprite);
```

### Règle essentielle
La texture doit vivre au moins aussi longtemps que le sprite.

### Problème classique
Ne fais pas ça :

```cpp
sf::Sprite createSprite()
{
	sf::Texture texture;
	texture.loadFromFile("assets/player.png");
	sf::Sprite sprite(texture);
	return sprite;
}
```

La texture locale est détruite à la fin de la fonction.

### Bonne approche
Stocker les textures dans un gestionnaire de ressources.

---

## Gestion du temps et des FPS

### Pourquoi c’est important
Sans gestion du temps, le jeu ira trop vite ou trop lentement selon la machine.

### Delta time
Le `dt` est le temps écoulé entre deux frames.

```cpp
sf::Clock clock;
while (window.isOpen())
{
	float dt = clock.restart().asSeconds();
}
```

### Utilisation

```cpp
position.x += vitesse * dt;
```

### Deux approches possibles

#### 1. Mise à jour dépendante du temps
Simple, pratique pour commencer.

#### 2. Fixed timestep
Plus stable pour la physique et les collisions.

Pour PixMH, tu peux commencer simple, puis passer à une structure plus solide ensuite.

---

## Input clavier/souris

### Vérifier une touche maintenue

```cpp
if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z))
{
	// avancer
}
```

### Vérifier la souris

```cpp
if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
{
	// attaque
}
```

### Différence importante
- **pollEvent** : utile pour les actions ponctuelles.
- **isKeyPressed** : utile pour les mouvements continus.

### Pour PixMH
Tu as déjà une base de contrôles prévue :
- ZQSD pour bouger,
- espace pour roulade,
- clic gauche pour attaque,
- clic droit pour viser,
- I pour l’inventaire,
- Échap pour le menu,
- Tab ou M pour la map.

---

## Organisation du projet

Ne mets pas tout dans `main.cpp`.

### Organisation simple conseillée

```text
PixMH/
├─ assets/
│  ├─ textures/
│  ├─ sounds/
│  ├─ fonts/
│  └─ maps/
├─ include/
├─ src/
├─ lib/
├─ main.cpp
└─ README.md
```

### Ce que tu peux mettre dans `src`
- `Game.cpp`
- `Player.cpp`
- `Enemy.cpp`
- `ResourceManager.cpp`
- `Scene.cpp`
- `HUD.cpp`

---

## Architecture recommandée pour PixMH

Pour ton jeu, une architecture simple et propre serait :

### 1. `Game`
Gère la fenêtre, la boucle, les scènes.

### 2. `Scene`
Représente un écran ou un état du jeu :
- menu principal,
- zone de chasse,
- hub,
- pause.

### 3. `Entity`
Représente un objet mobile ou interactif :
- joueur,
- monstre,
- PNJ.

### 4. `Component` ou sous-système
Pour garder le code propre :
- animation,
- collision,
- inventaire,
- attaque,
- IA.

### Recommandation
Commence simple :
- `Game`
- `Player`
- `Enemy`
- `Scene`
- `ResourceManager`

Puis ajoute la complexité ensuite.

---

## Joueur, mouvement et caméra

### Mouvement simple

```cpp
void Player::update(float dt)
{
	sf::Vector2f movement(0.f, 0.f);

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z))
		movement.y -= speed * dt;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
		movement.y += speed * dt;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q))
		movement.x -= speed * dt;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
		movement.x += speed * dt;

	sprite.move(movement);
}
```

### Caméra

```cpp
sf::View view = window.getDefaultView();
view.setCenter(playerPosition);
window.setView(view);
```

### Conseil
La caméra doit suivre le joueur, mais pas trop brutalement. Tu pourras ajouter un lissage plus tard.

---

## Tilemaps et zones de jeu

Un jeu de type chasse/exploration repose souvent sur des cartes en tuiles.

### Principe
- chaque case = une tile,
- les tiles forment la map,
- certaines tiles bloquent le joueur,
- d’autres contiennent des ressources.

### Structure possible

```text
0 = vide
1 = sol
2 = mur
3 = eau
4 = ressource
5 = spawn monstre
```

### À prévoir
- taille de la tile,
- grille de collision,
- couche de décor,
- couche de gameplay.

### Pour PixMH
Les zones de chasse peuvent être construites en couches :
- fond,
- décor,
- collisions,
- spawn ennemis,
- loot.

---

## Collisions

Les collisions seront essentielles pour :
- empêcher le joueur de traverser les murs,
- déclencher les combats,
- ramasser des objets,
- interagir avec le décor.

### Collisions de base avec rectangles

```cpp
sf::FloatRect playerBounds = player.getGlobalBounds();
sf::FloatRect wallBounds = wall.getGlobalBounds();

if (playerBounds.intersects(wallBounds))
{
	// collision
}
```

### Conseil
Commence avec des collisions simples en rectangle avant d’aller vers des systèmes plus complexes.

---

## Animation 2D

Les animations donnent vie au jeu.

### Principe
Une animation est une suite de frames affichées à intervalle régulier.

### Exemple logique
- idle,
- walk,
- attack,
- roll,
- hit,
- death.

### Structure possible

```cpp
class Animation
{
public:
	void update(float dt);
	void setFrames(std::vector<sf::IntRect> frames);
	void applyTo(sf::Sprite& sprite);

private:
	std::vector<sf::IntRect> frames;
	std::size_t currentFrame = 0;
	float timer = 0.f;
	float frameTime = 0.1f;
};
```

### Conseil
Pour un jeu comme PixMH, garde les états d’animation séparés de la logique de déplacement.

---

## Textes, UI et HUD

### Charger une police

```cpp
sf::Font font;
if (!font.loadFromFile("assets/fonts/main.ttf"))
{
	return -1;
}
```

### Afficher un texte

```cpp
sf::Text text(font);
text.setString("PV : 100");
text.setCharacterSize(24);
text.setFillColor(sf::Color::White);
text.setPosition(20.f, 20.f);
window.draw(text);
```

### UI utile pour PixMH
- barre de vie,
- barre d’endurance,
- mini-map,
- notifications de loot,
- fenêtre d’inventaire,
- interface de forge.

### Bon réflexe
N’affiche pas l’UI avec la même logique que le gameplay. Sépare les deux.

---

## Audio

SFML gère facilement le son.

### Sons courts
Pour les effets de combat, menu, loot.

```cpp
sf::SoundBuffer buffer;
buffer.loadFromFile("assets/sounds/hit.wav");

sf::Sound sound(buffer);
sound.play();
```

### Musique
Pour les ambiances de zone ou du hub.

```cpp
sf::Music music;
music.openFromFile("assets/music/theme.ogg");
music.play();
```

### Conseil
- garde les sons courts pour les effets,
- utilise la musique pour l’ambiance,
- pense à charger les ressources une seule fois.

---

## Menus et scènes

Un jeu sérieux a besoin de plusieurs états.

### Exemples de scènes
- Menu principal
- Options
- Hub
- Zone de chasse
- Pause
- Game over

### Approche simple
Créer une interface commune :

```cpp
class IScene
{
public:
	virtual ~IScene() = default;
	virtual void handleEvent(const sf::Event& event) = 0;
	virtual void update(float dt) = 0;
	virtual void render(sf::RenderWindow& window) = 0;
};
```

### Pourquoi c’est utile
Tu peux changer de scène sans réécrire toute la logique du jeu.

---

## Inventaire, loot et équipements

C’est un gros morceau pour PixMH.

### Idée de base
Créer des structures simples :

```cpp
struct Item
{
	int id;
	std::string name;
	std::string description;
	int rarity;
};
```

### Inventaire

```cpp
class Inventory
{
public:
	void addItem(const Item& item);
	bool removeItem(int id);

private:
	std::vector<Item> items;
};
```

### Équipement
Sépare :
- arme,
- armure,
- accessoires,
- consommables.

### Loot
Le loot peut dépendre de :
- type de monstre,
- zone,
- rareté,
- moment de la mort ou de la fuite.

### Conseil
Commence avec un loot table simple avant de faire un système complexe.

---

## Sauvegarde et chargement

Le jeu devra sûrement sauvegarder :
- progression du joueur,
- inventaire,
- équipement,
- zone débloquée,
- ressources.

### Format simple au début
Tu peux utiliser un fichier texte ou JSON.

### Exemple d’informations à sauvegarder
- niveau du joueur,
- argent,
- items,
- arme équipée,
- position actuelle.

### Conseil
Ne complexifie pas trop au début. Une sauvegarde simple vaut mieux qu’une architecture trop lourde.

---

## Conseils de code C++ pour un vrai projet

### 1. Évite de tout mettre dans `main.cpp`

### 2. Sépare déclaration et implémentation
- `.hpp` pour la déclaration,
- `.cpp` pour le code.

### 3. Utilise `std::vector`, `std::string`, `std::unique_ptr`
Ils sont très utiles pour un jeu.

### 4. Limite les copies inutiles
Passe souvent les gros objets par référence `const&`.

### 5. Nomme clairement tes classes
Exemples :
- `Player`
- `Enemy`
- `Inventory`
- `SceneManager`
- `ResourceManager`

### 6. Garde des responsabilités courtes
Une classe = une responsabilité principale.

### 7. Écris d’abord simple
Tu pourras optimiser après.

### 8. Ajoute du code testable
Plus ton code est séparé, plus il sera facile à améliorer.

---

## Plan d’apprentissage conseillé

### Étape 1 : comprendre SFML
- fenêtre
- événements
- dessin
- textures

### Étape 2 : coder le joueur
- déplacement
- input
- caméra

### Étape 3 : créer une scène jouable
- map simple
- collisions
- HUD

### Étape 4 : ajouter un ennemi
- déplacement basique
- détection du joueur
- combat simple

### Étape 5 : ajouter le loot
- inventaire
- drop
- ramassage

### Étape 6 : créer le hub
- forge
- vendeur
- gestion d’équipement

### Étape 7 : structurer le jeu
- scenes
- managers
- menus
- sauvegarde

---

## Erreurs fréquentes

### 1. Texture détruite trop tôt
Toujours garder les textures vivantes.

### 2. Tout faire dans une seule classe
Le projet devient impossible à maintenir.

### 3. Ignorer le delta time
Le jeu devient dépendant du PC.

### 4. Mélanger logique et rendu
Sépare `update()` et `render()`.

### 5. Faire trop compliqué trop tôt
Commence par une version jouable minimale.

### 6. Recharger les ressources en boucle
Charge une seule fois puis réutilise.

### 7. Ne pas tester souvent
Teste après chaque étape importante.

---

## Checklist pour PixMH

### Base technique
- [ ] SFML bien configuré
- [ ] fenêtre qui s’ouvre
- [ ] boucle de jeu propre
- [ ] gestion des événements
- [ ] rendu de base

### Joueur
- [ ] déplacement ZQSD
- [ ] roulade
- [ ] attaque
- [ ] caméra

### Monde
- [ ] première zone
- [ ] collisions
- [ ] décor
- [ ] ressources

### Combat
- [ ] premier monstre
- [ ] détection
- [ ] dégâts
- [ ] mort / fuite
- [ ] loot

### Interface
- [ ] vie
- [ ] inventaire
- [ ] map
- [ ] menu pause

### Progression
- [ ] forge
- [ ] amélioration d’équipement
- [ ] vendeur
- [ ] sauvegarde

---

## Conclusion

Si tu veux faire avancer PixMH proprement, la bonne stratégie est :

1. maîtriser SFML,
2. structurer ton C++,
3. faire une version jouable simple,
4. ajouter du contenu progressivement.

Le plus important n’est pas d’avoir beaucoup de code, mais d’avoir une base propre, claire et extensible.

---

## Prochaine étape recommandée

Créer un **premier socle technique** avec :
- une fenêtre SFML,
- une classe `Game`,
- une classe `Player`,
- une classe `ResourceManager`,
- une scène de test.

C’est la meilleure base pour commencer PixMH sérieusement.
