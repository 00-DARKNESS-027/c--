// File: Main.cpp

#include <iostream>
#include "hederMain/GamePanel.h" // Include la definizione della classe tradotta

// L'equivalente di JFrame Window non è più una variabile statica pubblica
// qui, perché è gestita internamente da GamePanel tramite sf::RenderWindow.
// Se la classe Main ha bisogno di esporre la finestra, usiamo un riferimento.

// La funzione main() è il punto di ingresso in C++
int main() {
    // 1. Crea il pannello di gioco personalizzato (equivalente a 'new PannelloGioco()')
    // Tutte le configurazioni di dimensione e SFML avvengono nel costruttore di GamePanel.
    GamePanel gamePanel;

    // --- Traduzione delle Configurazioni Iniziali ---

    // 2. Impostazione del Titolo e Proprietà della Finestra
    // Window.setTitle("ESCAPE FROM THE UNIBA");
    // Window.setResizable(false);
    // Window.setUndecorated(true);
    // Questi sono già gestiti all'interno del costruttore di GamePanel
    // o dalla sua finestra SFML interna (`gamePanel.window`).

    // 3. Imposta l'icona della finestra
    // sf::Image icon;
    // if (icon.loadFromFile("icons/heart_full.png")) {
    //     gamePanel.window.setIcon(icon.getSize().x, icon.getSize().y, icon.getPixelsPtr());
    // } else {
    //     std::cerr << "Attenzione: Impossibile caricare l'icona del cuore." << std::endl;
    // }
    
    // 4. Caricamento della configurazione
    // try { gamePanel.config.loadConfig(); }
    // gamePanel.config->loadConfig(); // Assumendo che Config sia pronto e sia un puntatore

    // 5. Gestione del Fullscreen
    // if (gamePanel.fullScreenOn) { gamePanel.setFullScreen(); }
    // Questa logica deve avvenire dopo il caricamento della configurazione,
    // usando il metodo che hai definito in GamePanel.h/cpp.
    // if (gamePanel.fullScreenOn) {
    //     gamePanel.setFullScreen();
    // }


    // *** Nota sulla Configurazione Swing non necessaria in SFML: ***
    // Window.add(gamePanel);      // Non necessario, GamePanel *è* la finestra (o la contiene)
    // Window.pack();              // Non necessario, le dimensioni sono definite
    // Window.setLocationRelativeTo(null); // Non necessario, gestito dal sistema operativo o da una chiamata a setPosition
    // Window.setVisible(true);    // Non necessario, la finestra SFML è visibile per impostazione predefinita

    // 6. Configura il gioco (Inizializza oggetti, tile, etc.)
    gamePanel.setupGame();

    // 7. Avvia il ciclo di gioco (sostituisce startGameThread e run())
    // Questa chiamata bloccherà il main loop finché la finestra non viene chiusa.
    gamePanel.startGameLoop();

    return 0; // Il programma termina quando startGameLoop ritorna (la finestra è chiusa)
}