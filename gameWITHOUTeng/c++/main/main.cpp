#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>

// Include il file di intestazione per la classe di gioco (PannelloGioco)
// Presupponiamo che PannelloGioco ora gestisca la logica di gioco e il rendering
#include "GamePanel.h" // Sostituisce PannelloGioco.java

// L'equivalente della variabile statica Main.Window non è necessario con SFML,
// la finestra è di solito creata e gestita all'interno di main o di una classe.
// Se fosse necessario accedere alla finestra, si passerebbe un riferimento.

int main() {
    // Definizione della finestra del gioco (l'equivalente di JFrame + PannelloGioco)
    // Usiamo una classe GamePanel che contiene la finestra SFML
    GamePanel gamePanel;

    // --- Impostazioni della Finestra (Simili a JFrame in Java) ---

    // La finestra viene creata nel costruttore di GamePanel.
    // Presupponiamo che GamePanel.h definisca la dimensione.

    // Imposta il titolo della finestra
    // L'impostazione del titolo può avvenire nel costruttore o subito dopo
    // gamePanel.setTitle("ESCAPE FROM THE UNIBA"); // Supponendo un metodo setter

    // Chiude il programma quando la finestra viene chiusa (comportamento predefinito di SFML)
    // sf::Event::Closed gestirà questo aspetto all'interno del ciclo di gioco.

    // Impedisce il ridimensionamento della finestra
    // sf::Style::Close o sf::Style::Titlebar | sf::Style::Close | sf::Style::Minimize

    // Imposta l'icona della finestra (Equivalente di setIconImage)
    // Nota: La gestione delle risorse (percorsi) è diversa in C++
    /*
    sf::Image icon;
    if (icon.loadFromFile("icons/heart_full.png")) {
        gamePanel.setIcon(icon); // Supponendo un metodo setIcon in GamePanel
    } else {
        std::cerr << "Errore caricamento icona!" << std::endl;
        // Gestione errore
    }
    */

    // Rimuovere la barra del titolo (Equivalente di setUndecorated(true))
    // Questo si imposta durante la creazione della finestra con uno stile specifico (sf::Style::None).

    // --- Caricamento Configurazione ---
    /*
    try {
        gamePanel.loadConfig(); // Supponendo un metodo loadConfig
    } catch (...) { // Gestione eccezioni in C++
        std::cerr << "Errore caricamento configurazione!" << std::endl;
    }

    // Gestione del Fullscreen
    if (gamePanel.isFullScreenOn()) {
        // La modalità fullscreen si imposta ricreando la finestra
        // con sf::Style::Fullscreen o al momento della creazione iniziale.
    } else {
        // Finestra normale
    }
    */

    // Centra la finestra sullo schermo (SFML non ha una funzione diretta, si usano le API del sistema operativo)
    // Spesso si imposta la posizione della finestra manualmente.

    // Rende la finestra visibile (comportamento predefinito di SFML: è visibile dopo la creazione)

    // --- Configurazione e Avvio del Gioco (Equivalente di setupGame e startGameThread) ---
    // In SFML, il ciclo di gioco è di solito un ciclo 'while' nel main o in un metodo 'run' della classe di gioco.
    gamePanel.setupGame();
    gamePanel.startGameLoop(); // Simula l'avvio del thread di gioco e contiene il loop principale.

    return 0;
}