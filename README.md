Flux Deck Card Game

1. Project Introduction 
In the C++ card game Flux Deck, a human player takes on the machine. The winner of each round is decided by three phases of rules and a tailored deck of fifty unique cards.

The project's primary goal is to use C++ programming concepts—such as structures, vectors, functions, dynamic memory allocation, and randomization—to implement the card game rules.


2. Game Objective 
The goal is to outscore the machine by winning each round.

There are twenty-five rounds in the game. Every round, each player receives one card, and no card is utilised more than once.





3. Deck Sturcture
The deck contains 50 unique cards, created using five values , five suits and two charge types.

Category.                 Available options 
Values                    A, B, C, D, E
Suits                     Mercury, Venus, Mars, Jupiter, Saturn
Charges.                  Positive, Negative

Note: Each combination of suit, value and charge represents a unique card.

4. Game Rules

Stage 1- Round Adjustment

Depending on whether the round number is even or odd, the card values are changed.
- In odd rounds, the value of each card is decreased by one.
- In even rounds, the value of each card is raised by one.

The range of acceptable card values is 1 to 5. A card immediately loses if it goes outside of this range. The round is a draw if both cards are deemed illegitimate.

Stage 2- Suit Comperison

The hierarchy of the suits is cyclical. A winning card gains extra value based on the comparison:

Result                            Bonus
Narrow victory                    +1
Decisive victory                  +2
Same suit                         0



Stage 3- Final Comparson
The card with the higher adjusted value wins after the adjustments and suit comparison.

The outcome is determined by the charges on both cards if their values are equal:
- Negative charge prevails in odd rounds.
- Positive charge prevails in even rounds.
- The round is a draw if the charges are equal.

5. Implementation Details

To make the program simpler to comprehend and maintain, the game was created in C++ and divided into distinct functions.

The application makes use of:

- To represent individual cards, use the struct Card.
- To store the deck, use vector<Card*>.
- Using dynamic memory allocation, card instances are created.
- To shuffle the deck, use the C++ random library.
- features for managing gameplay, creating cards, changing values, and comparing suits.

Additionally, the computer records the scores of both players throughout the course of the 25 rounds and declares the winner.


6. Compilation and Execution 
 The program can be compiled using the Clang++ compiler with the C++14 Standard.

Open a new terminal in the project directory and run:

clang++ -std=c++14 flux_cards.cpp -o flux_game

To start the game, execute:
./flux_game

7. Project Structure 
the Project files are organised as follow: 

fluxDeck/
├── flux_cards.cpp
├── flux_game
├── README.md
├── screenshots/
└── src/
    └── flux_cards_backup.cpp
The screenshots folder holds the development and testing evidence, while flux_cards.cpp contains the core source code.


8. Screenshots and Testing Evidence
The development process, game stage implementation, and testing outcomes are depicted in the following screenshots.

8. Screenshots and Testing Evidence

The following screenshots show the development process, implementation of the game stages and testing results.

Screenshot 1 – Flux Deck Creation, Shuffle and Initial Gameplay (Successful Execution)

Screenshot 2 – Stage 1 Round Value Adjustment

Screenshot 3 – Stage 1 Automatic Loss Test

Screenshot 4 – Stage 1 Restored Game Test

Screenshot 5 – Stage 1 Even Round Test

Screenshot 6 – Stage 2 Suit Comparison Testing

Screenshot 7 – Initial C++ Compilation and Card Shuffle Test

Screenshot 8 – Stage 1 and Stage 2 Gameplay Testing

Screenshot 9 – Stage 3 Final Card Comparison and Gameplay Testing

Screenshot 10 – Stage 3 Odd-Round Charge Comparison Test

Screenshot 11 – Stage 3 Even-Round Charge Comparison Test

Screenshot 12 – Stage 3 Equal-Charge Draw Test

Screenshot 13 – Restoring Random Card Selection and Stage 1 Testing

Screenshot 14 – Successful Testing of Single-Round Gameplay

Screenshot 15 – Multiple-Round Gameplay and Final Result

Screenshot 16 – Multiple-Round Gameplay and Final Result

Screenshot 17 – Improved Card Charge Display and 25-Round Gameplay

- All screenshots are stored in the screenshots directory.

9. GITHub Repository
The project source code and development history are available on GitHub:

https://github.com/mujahedahmadi629-hub/Flux_Deck_Game.git