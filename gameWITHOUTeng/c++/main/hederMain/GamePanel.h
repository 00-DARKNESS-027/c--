// File: GamePanel.h

#ifndef GAME_PANEL_H
#define GAME_PANEL_H

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <algorithm>
#include <memory> 
#include <cmath> // Per funzioni matematiche

// Forward Declarations per evitare dipendenze circolari e velocizzare la compilazione
class Player;
class SuperObject;
class Entity;
class TileManager;
class KeyHandler;
class CollisionCheckout;
class LevelStart;
class UI;
class Config;
class Sound;
class CutsceneManager;
class Map;
class ChangeMap;
class OBJ_Door; 

class GamePanel {
public:
    // --- Costanti del Display (public/static constexpr) ---
    static constexpr int originalTileSize = 16;
    static constexpr int scale = 3;
    static constexpr int tileSize = originalTileSize * scale;
    static constexpr int maxScreenCol = 20;
    static constexpr int maxScreenRow = 12;
    static constexpr int screenWidth = tileSize * maxScreenCol;
    static constexpr int screenHeight = tileSize * maxScreenRow;
    static constexpr int FPS = 60;

    // --- Costanti del Mondo ---
    static constexpr int maxWorldCol = 50;
    static constexpr int maxWorldRow = 50;
    static constexpr int maxMap = 10;

    // --- Stati del Gioco (Simili agli stati Java) ---
    static constexpr int titleState = 0;
    static constexpr int playState = 1;
    static constexpr int pauseState = 2;
    static constexpr int dialogueState = 3;
    static constexpr int dialogueOption = 4;
    static constexpr int optionState = 5;
    static constexpr int fullMapState = 6;
    static constexpr int stopGame = 7;
    static constexpr int creditsState = 8;
    static constexpr int escapedState = 9;

    // --- Variabili Pubbliche (Memori di Classe in C++) ---
    // Queste dovrebbero essere puntatori o smart pointers per le classi pesanti
    std::unique_ptr<ChangeMap> cambioMappaManager;
    std::unique_ptr<CutsceneManager> csManager;
    std::unique_ptr<TileManager> tileM;
    std::unique_ptr<KeyHandler> keyH;
    std::unique_ptr<Sound> music;
    std::unique_ptr<Sound> se;
    std::unique_ptr<CollisionCheckout> cChecker;
    std::unique_ptr<LevelStart> aSetter;
    std::unique_ptr<UI> ui;
    std::unique_ptr<Config> config;
    std::unique_ptr<Map> map;
    
    // Player
    std::unique_ptr<Player> player;

    // Array di oggetti e entità (uso std::vector o puntatori grezzi come in Java, ma con dimensione fissa)
    // Nota: L'uso di array multidimensionali C-style [maxMap][N] è tradotto qui in array statici di puntatori
    SuperObject* obj[maxMap][40] = {nullptr};
    Entity* npc[maxMap][40] = {nullptr};
    Entity* monster[maxMap][10] = {nullptr};
    Entity* projectile[maxMap][10] = {nullptr};
    Entity* iTile[maxMap][10] = {nullptr};
    std::vector<Entity*> entityList; // Uso di std::vector al posto di ArrayList

    // Variabili di Stato
    int currentMap = 6;
    int gameState = titleState;
    bool fullScreenOn = false;

    // Timer per stopGame
    int stopGameTimer = 0;
    static constexpr int stopGameDuration = 300;

    // Variabili per il Rendering (SFML)
    sf::RenderWindow window;
    sf::View gameView; // Per gestire la telecamera e lo zoom

    // Variabili per il Debug/Loop
    int screenWidth2;
    int screenHeight2;

private:
    // Buffer per il disegno (equivalente a BufferedImage/Graphics2D)
    // SFML usa una sf::RenderTexture per il disegno in un buffer temporaneo
    sf::RenderTexture tempScreen;
    bool creditsMusicPlayed = false;
    int escapedTimer = 0;

public:
    // --- Costruttore e Distruttore ---
    GamePanel();
    ~GamePanel();

    // --- Metodi Pubblici (Equivalenti alle funzioni Java) ---
    void restartGame();
    void setupGame();
    void setFullScreen(); // setFullSceen in Java
    void startGameLoop(); // Sostituisce startGameThread e il metodo run()
    
    void update();
    void drawToTempScreen();
    void drawToScreen(); // In SFML è window.display()
    void drawDebugText(sf::Time drawTime, int drawCount); // Metodo helper per il debug

    void playMusic(int i);
    void stopMusic();
    void playSE(int i);

private:
    // Funzioni helper interne
    void sortEntityList();
};

#endif // GAME_PANEL_H