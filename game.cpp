#include "game.h"
#include <iostream>
#include <limits>
#include <string>
#include <vector>
using namespace std;

Game::Game() {
}

//start and play again loop
void Game::run() {
    cout << "Welcome to Blackjack!\n\n"; //
    
    // Setup players and prepare the deck before starting the main game loop
    setupPlayers();
    prepareDeck();

    // Main game loop
    bool keepPlaying = true;
    while (keepPlaying) {
        resetRound();
        dealInitialCards();
        displayOpeningHands();
        startRound();
        displayResults();
        
        keepPlaying = askPlayAgain();
    }
}

//get players info
void Game::setupPlayers() {
    int numPlayers = 0;
    
    cout << "Enter the number of players";
    while (!(cin >> numPlayers) || numPlayers < 1) {// Validate input
        cout << "Please enter a valid number of players (1 or more): ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear the input buffer
    } 

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear the input buffer

    for (int i = 0; i < numPlayers; i++) {// Get player names
        string playerName;
        cout << "Enter name for Player " << (i + 1) << ": ";
        getline(cin, playerName);

        if (playerName.empty()) {// If no name is provided, assign a default name like Player 2 for example
            playerName = "Player " + to_string(i + 1);
        }

        players.push_back(Player(playerName));// Create and add player to the vector
    }
}

//round start
void Game::startRound() {
    for (Player& player : players) {// Each player takes their turn
        if (deck.cardsRemaining() == 0) {// Check if the deck is empty before a player's turn
            cout << "Deck is empty. Reshuffling...\n";
            break;
        }

        player.takeTurn(deck);
    }

    if (!allPlayersBusted()) {// If not all players busted, dealer takes turn
        dealer.takeTurn(deck);
    }
    else {// If all players busted, dealer wins automatically
        cout << "All players busted. Dealer wins this round.\n";
    }
}

//reset round
void Game::resetRound() {
    if (deck.cardsRemaining() < 15) { // Arbitrary threshold to reshuffle
        cout << "Reshuffling the deck...\n";
        prepareDeck();
    }

    for (Player& player : players) {// Reset each player's hand and busted status
        player.resetForRound();
    }
    
    dealer.resetForRound();
}

//check before starting a round
void Game::prepareDeck() {
    // Initialize and shuffle the deck
    deck.initialize();
    deck.shuffle();
}

void Game::dealInitialCards() {// Deal two cards to each player and the dealer
    for (int i = 0; i < 2; i++) {
        for (Player& player : players) {// Deal to each player
            player.getHand().addCard(deck.draw());
        }
        dealer.getHand().addCard(deck.draw());// Deal to dealer
    }
}

void Game::displayOpeningHands() const {// Display the dealer's hand and each player's hand
    cout << "\n--- Opening Hands ---\n";
    dealer.displayHand();

    for (const Player& player : players) {// Display each player's hand
        displayPlayerHand(player);
    }
}

void Game::displayPlayerHand(const Player& player) const {// Display a specific player's hand
    cout << player.getName() << "'s hand: \n";

    const vector<Card>& cards = player.getHand().getCards();// Get the cards in the player's hand
    for (const Card& card : cards) {// Display each card
        cout << card.toString() << "\n";
    }

    cout << "Total: " << player.getHand().calculateTotal() << "\n\n";
}

bool Game::allPlayersBusted() const {// Check if all players have busted
for (const Player& player : players) {// Iterate through each player
        if (!player.isBusted()) {// If any player is not busted, return false
            return false;
        }
    }
    return true;
}

void Game::displayResults() const {// Display the results of the round
    cout << "\n--- Round Results ---\n";

    // Reveal dealer's hidden card and display dealer's hand
    int dealerTotal = dealer.getHand().calculateTotal();
    bool dealerBusted = dealer.getHand().isBust();

    for (const Player& player : players) {
        int playerTotal = player.getHand().calculateTotal();// Get the total value of the player's hand

        cout << player.getName() << "; " ;
        
        // Display the result based on the player's and dealer's totals
        if (player.isBusted()) {
            cout << "Busted, loses.\n";
        }
        else if (dealerBusted) {
            cout << "Dealer busted, wins! \n";
        }
        else if (playerTotal > dealerTotal) {
            cout << "Wins with " << playerTotal << " against dealer's " << dealerTotal << ". \n";
        }
        else if (playerTotal == dealerTotal) {
            cout << "Push (tie) with " << playerTotal << ". \n";
        }
        else {
            cout << "Loses with " << playerTotal << " against dealer's " << dealerTotal << ". \n";
        }
    }
    
}

bool Game::askPlayAgain() const {// Ask the user if they want to play another round
    string response;

    cout << "\nDo you want to play another round? (y/n): ";
    cin >> response;

    return (response == "y" || response == "Y");// Return true if the user wants to play again, false otherwise
}