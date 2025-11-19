// File: GamePanel.cpp

#include "hederMain/GamePanel.h"
//#include "Main.h" // Se necessario per accedere a Main::Window

// Include le implementazioni delle altre classi (Entity, Player, etc.)
// ... (omessi per brevità)

// --- Costruttore ---
GamePanel::GamePanel() : 
    // Inizializza la finestra SFML nel Costruttore
    window(sf::VideoMode(screenWidth, screenHeight), "ESCAPE FROM THE UNIBA", sf::Style::Titlebar | sf::Style::Close),
    // Inizializza gli smart pointers (passando 'this')
    cambioMappaManager(std::make_unique<ChangeMap>(this)),
    csManager(std::make_unique<CutsceneManager>(this)),
    tileM(std::make_unique<TileManager>(this)),
    keyH(std::make_unique<KeyHandler>(this)), // Passa 'this' se KeyHandler ha bisogno del riferimento a GamePanel
    music(std::make_unique<Sound>()),
    se(std::make_unique<Sound>()),
    cChecker(std::make_unique<CollisionCheckout>(this)),
    aSetter(std::make_unique<LevelStart>(this)),
    ui(std::make_unique<UI>(this)),
    config(std::make_unique<Config>(this)),
    map(std::make_unique<Map>(this)),
    player(std::make_unique<Player>(this, keyH.get())) // Passa il puntatore grezzo a KeyHandler
{
    window.setFramerateLimit(FPS);
    window.setKeyRepeatEnabled(false); // Simile a come KeyHandler gestisce il keypress

    // Inizializzazione delle variabili per lo schermo
    screenWidth2 = screenWidth;
    screenHeight2 = screenHeight;

    // Buffer temporaneo (equivalente a BufferedImage)
    if (!tempScreen.create(screenWidth, screenHeight)) {
        std::cerr << "Errore: Impossibile creare sf::RenderTexture." << std::endl;
    }
}

// --- Distruttore ---
GamePanel::~GamePanel() {
    // La memoria allocata con unique_ptr viene pulita automaticamente.
    // Dobbiamo pulire solo gli array di puntatori grezzi (obj, npc, monster, etc.)
    for (int m = 0; m < maxMap; ++m) {
        for (int i = 0; i < 40; ++i) {
            delete obj[m][i];
            obj[m][i] = nullptr;
            delete npc[m][i];
            npc[m][i] = nullptr;
        }
        for (int i = 0; i < 10; ++i) {
            delete monster[m][i];
            monster[m][i] = nullptr;
            delete projectile[m][i];
            projectile[m][i] = nullptr;
            delete iTile[m][i];
            iTile[m][i] = nullptr;
        }
    }
}

// --- setupGame (Inizializza la mappa e lo stato) ---
void GamePanel::setupGame() {
    map->createWorldMap();
    aSetter->setObject();
    aSetter->setNPC();
    
    // Caricamento configurazione (se necessario)
    // config->loadConfig(); 

    gameState = titleState;

    if (fullScreenOn) {
        setFullScreen();
    }
    playMusic(3);
}

// --- restartGame ---
void GamePanel::restartGame() {
    // La logica di pulizia della memoria deve avvenire qui prima della riassegnazione,
    // o nel Distruttore. Per semplicità, ipotizziamo il reset degli array come in Java.
    // N.B.: In C++ gli array originali DEVONO essere puliti dalla memoria (delete) prima di essere ricreati.
    
    // Per un esempio completo, dovresti chiamare il Distruttore o implementare la pulizia qui.
    // Qui simuliamo il reset ricreando l'oggetto Player e pulendo la entityList.
    player = std::make_unique<Player>(this, keyH.get());
    entityList.clear();
    currentMap = 0;
    setupGame();
    gameState = playState;
}

// --- setFullScreen (setFullSceen in Java) ---
void GamePanel::setFullScreen() {
    // In SFML, si ricrea la finestra con le nuove impostazioni
    sf::VideoMode fullscreenMode = sf::VideoMode::getFullscreenModes()[0];
    
    window.create(fullscreenMode, "ESCAPE FROM THE UNIBA", sf::Style::Fullscreen);
    
    // Aggiorna le dimensioni di visualizzazione
    screenWidth2 = fullscreenMode.width;
    screenHeight2 = fullscreenMode.height;
    
    // Assicurati che il framerate e l'input siano mantenuti
    window.setFramerateLimit(FPS);
    window.setKeyRepeatEnabled(false);
}

// --- startGameLoop (Sostituisce startGameThread e run()) ---
void GamePanel::startGameLoop() {
    // Clock SFML per misurare il tempo
    sf::Clock clock;
    sf::Time drawInterval = sf::seconds(1.0f / FPS); // Tempo ideale tra un frame e l'altro
    sf::Time timer = sf::Time::Zero;
    int drawCount = 0;
    
    // Loop principale del gioco
    while (window.isOpen()) {
        sf::Time deltaTime = clock.restart(); // Tempo trascorso dall'ultimo frame

        // Gestione degli Eventi (Input)
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            // Qui gestisci gli eventi della tastiera, reindirizzandoli a KeyHandler
            keyH->handleEvent(event); 
        }

        // Loop di Aggiornamento (Update)
        timer += deltaTime;
        if (timer >= drawInterval) {
            update();
            drawToTempScreen(); // Disegna sul buffer
            drawToScreen();     // Mostra il buffer sullo schermo (window.display())
            timer -= drawInterval;
            drawCount++;
        }
        
        // Timer FPS (Debug)
        // L'equivalente del timer >= 1000000000 (1 secondo) in Java
        if (drawCount >= FPS) {
            std::cout << "FPS: " << drawCount << std::endl;
            drawCount = 0;
        }
    }
}

// --- update ---
void GamePanel::update() {
    // L'uso di `->` (operatore freccia) sostituisce il `.` (operatore punto)
    // per chiamare metodi su puntatori (come gli unique_ptr).

    if (gameState == playState) {
        player->update();
        for (int i = 0; i < 40; i++) {
            if (npc[currentMap][i] != nullptr) {
                npc[currentMap][i]->update();
            }
        }
        // ... Logica di update per monster, projectile, ecc.
    }

    if (gameState == titleState) {
        if (csManager->sceneNum == csManager->NA && keyH->enterPressed) {
            keyH->enterPressed = false;
            stopMusic();
            playMusic(0);
            csManager->startOpening();
            gameState = playState;
            return;
        }
    }
    
    // ... Altri blocchi di logica come escapedState, creditsState, pauseState ...

    if (cambioMappaManager != nullptr) {
        cambioMappaManager->cambioMappa(false);
    }
    
    // Logica OBJ_Door (Casting dinamico in C++)
    for (int i = 0; i < 40; i++) {
        // Simile a 'instanceof' in Java, qui si usa dynamic_cast.
        OBJ_Door* door = dynamic_cast<OBJ_Door*>(obj[currentMap][i]);
        if (door != nullptr) {
            door->update();
        }
    }
}

// --- drawToTempScreen ---
void GamePanel::drawToTempScreen() {
    // In SFML, tempScreen (RenderTexture) è il nostro buffer G2D
    tempScreen.clear(sf::Color::Black); // Pulizia dello schermo

    // Misurazione del tempo di disegno (Debug)
    sf::Clock drawClock;

    if (gameState == escapedState) {
        ui->drawEscaped(tempScreen); // Passa la sf::RenderTexture
        tempScreen.display(); // Finalizza il disegno sulla texture
        return;
    }
    
    // ... Logica csManager, titleState, fullMapState, etc. ...
    
    // Logica di disegno del gioco
    if (gameState == playState) {
        tileM->draw(tempScreen); 
        
        // Disegno degli oggetti (iTile, obj, npc, player)

        // 1. Aggiungi entità alla lista
        entityList.clear();
        entityList.push_back(player.get()); // Aggiungi il player

        for (int i = 0; i < 40; ++i) {
            if (npc[currentMap][i] != nullptr) {
                entityList.push_back(npc[currentMap][i]);
            }
        }
        // ... Aggiungi monster, iTile, obj (SuperObject dovrebbe disegnare per conto suo)

        // 2. Ordina la lista (Z-Depth rendering)
        sortEntityList();
        
        // 3. Disegna le entità ordinate
        for (Entity* en : entityList) {
            if (en != nullptr) {
                en->draw(tempScreen);
            }
        }
        
        // 4. Disegno finale (UI, Cutscene, Debug)
        map->drawMiniMap(tempScreen);
        csManager->draw(tempScreen);
        ui->draw(tempScreen);
    }
    
    // Debug
    if (keyH->showDebugText) {
        sf::Time drawTime = drawClock.getElapsedTime();
        // Chiama una funzione per disegnare il testo di debug
        // ... la logica del debug richiede un po' più di lavoro con SFML Text
    }

    tempScreen.display(); // Finalizza il disegno sulla texture
}

// --- drawToScreen (Equivalente al paintComponent in Java/Swing) ---
void GamePanel::drawToScreen() {
    // Ottiene lo sprite dalla RenderTexture
    sf::Sprite finalImage(tempScreen.getTexture());
    
    // Imposta le dimensioni di visualizzazione (FullScreen scaling)
    finalImage.setScale(
        (float)screenWidth2 / screenWidth, 
        (float)screenHeight2 / screenHeight
    );

    // Disegna l'immagine finale sulla finestra principale
    window.clear();
    window.draw(finalImage);
    window.display(); // Mostra il frame
}

// --- sortEntityList (Funzione helper per l'ordinamento) ---
void GamePanel::sortEntityList() {
    // Usiamo std::sort con un lambda per confrontare la posizione Y nel mondo (worldY)
    std::sort(entityList.begin(), entityList.end(), 
        [](const Entity* a, const Entity* b) {
            if (a == nullptr || b == nullptr) return false; // Gestione dei puntatori nulli
            return a->worldY < b->worldY;
        }
    );
}

// --- Gestione Audio ---
void GamePanel::playMusic(int i) {
    // Sostituisci music.setFile(i) con la logica di caricamento dei file audio SFML
    // music->setFile(i); 
    music->play();
    music->setLoop(true);
}

void GamePanel::stopMusic() {
    music->stop();
}

void GamePanel::playSE(int i) {
    // se->setFile(i);
    se->play();
}