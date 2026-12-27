// flux_cards_start.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <cstdlib>	 // Needed for rand() and srand()
#include <ctime>	 // Needed for time()
#include <vector>	 //need for vectors
#include <algorithm> //needed for the random shuffle
#include <random>

using namespace std;

struct Card
{
	char value;
	string suit;
	bool charge;
};

bool get_charge(int counter);
string get_suit();
char get_value();
void create_deck(vector<Card *> &flux_deck);
void shuffle_cards(vector<Card *> &flux_deck);
void test_shuffle(vector<Card *> &flux_deck); // this function is only for demo purposes
void play_game(vector<Card *> &flux_deck);
int get_card_value(char card_value);
int adjust_card_value(int value, int round_number);
int compare_suits(string player_suit, string opponent_suit);

int main()
{

	// Get a different random number each time the program runs
	srand(time(0));
	// create a vector of pointers to a card struct
	// in real life we do not make copies of cards as we play, so it makes sense to use pointers
	vector<Card *> flux_deck;

	// populate the vector with cards
	create_deck(flux_deck);
	cout << "Total cards: " << flux_deck.size() << endl;

	// shuffle the cards
	cout << "Before Shuffle" << endl;
	// test with the first few
	test_shuffle(flux_deck);

	shuffle_cards(flux_deck);
	cout << "After Shuffle" << endl;
	test_shuffle(flux_deck);
	play_game(flux_deck);
}

void play_game(vector<Card *> &flux_deck)
{

	int round_number = 1;

	Card *computer_card = flux_deck[0];
	Card *human_card = flux_deck[1];

	int computer_value = get_card_value(computer_card->value);
	int human_value = get_card_value(human_card->value);

	// STAGE 1: Adjust card values
	computer_value = adjust_card_value(computer_value, round_number);
	human_value = adjust_card_value(human_value, round_number);

	cout << "\nRound:" << round_number << endl;

	cout << "\nSTAGE 1: Value Adjustment" << endl;

	cout << "Computer adjusted value: " << computer_value << endl;
	cout << "Human adjusted value: " << human_value << endl;

	bool computer_out = (computer_value < 1 || computer_value > 5);
	bool human_out = (human_value < 1 || human_value > 5);

	if (computer_out && human_out)
	{
		cout << "Draw! Both cards are outside the valid range. " << endl;
		return;
	}
	else if (computer_out)
	{
		cout << "Human wins! Computer card is outside the valid range." << endl;
		return;
	}
	else if (human_out)
	{
		cout << " Computer winds! Human card is outside the valid range." << endl;
		return;
	}

	// STAGE 2: Compare suits
	cout << "\nSTAGE 2: Suit Comparison" << endl;

	cout << "Computer suit: " << computer_card->suit << endl;
	cout << "Human suit: " << human_card->suit << endl;

	int computer_suit_result =
		compare_suits(computer_card->suit, human_card->suit);

	int human_suit_result =
		compare_suits(human_card->suit, computer_card->suit);

	if (computer_suit_result > 0)
	{

		computer_value += computer_suit_result;

		cout << "Computer wins the suit comparison!" << endl;
		cout << "Computer receives a value bonus of "
			 << computer_suit_result << "." << endl;
	}
	else if (human_suit_result > 0)
	{
		human_value += human_suit_result;

		cout << "Human wins the suit comparison!" << endl;
		cout << "Human receives a value bonus of "
			 << human_suit_result << "." << endl;
	}
	else
	{
		cout << "Both suits are equal. No value bonus." << endl;
	}

	cout << "Computer value after Stage 2: "
		 << computer_value << endl;

	cout << "Human value after Stage 2: "
		 << human_value << endl;

	// STAGE 3: Final Comparison
	cout << "\nSTAGE 3: Final Comparison" << endl;

	cout << "Computer final value: " << computer_value << endl;
	cout << "Human final value: " << human_value << endl;

	if (computer_value > human_value)
	{
		cout << "Computer wins the round!" << endl;
	}
	else if (human_value > computer_value)
	{
		cout << "Human wins the round!" << endl;
	}
	else
	{
		cout << "Both cards have equal values." << endl;

		if (computer_card->charge == human_card->charge)
		{
			cout << "Both charges are equal. The round is a draw!" << endl;
			cout << "Each player receives one point." << endl;
		}
		else if (round_number % 2 == 1)
		{
			// odd round: Negative charge wins
			if (!computer_card->charge)
				cout << "Computer wins with Negative charge!" << endl;
			else
				cout << "Human wins with Negative charge!" << endl;
		}
		else
		{
			// Even round: Positive charge wins
			if (computer_card->charge)
				cout << "Computer wins with Positive charge!" << endl;
			else
				cout << " Human wins with Positive charge" << endl;
		}
	}
}

int get_card_value(char the_card_value)
{
	int int_value;
	switch (the_card_value)
	{
	case 'A':
		int_value = 1;
		break;
	case 'B':
		int_value = 2;
		break;
	case 'C':
		int_value = 3;
		break;
	case 'D':
		int_value = 4;
		break;
	case 'E':
		int_value = 5;
		break;
	}
	return int_value;
}
int adjust_card_value(int value, int round_number)
{
	if (round_number % 2 == 1)
	{
		return value - 1;
	}
	else
	{
		return value + 1;
	}
}
int compare_suits(string player_suit, string opponent_suit)
{

	string suits[5] = {
		"Mercury",
		"Venus",
		"Mars",
		"Jupiter",
		"Saturn"};

	int player_position = -1;
	int opponent_position = -1;

	for (int i = 0; i < 5; i++)
	{

		if (suits[i] == player_suit)
		{
			player_position = i;
		}

		if (suits[i] == opponent_suit)
		{
			opponent_position = i;
		}
	}
	if (player_position == -1 || opponent_position == -1)
	{
		return 0;
	}
	if (player_position == opponent_position)
	{
		return 0;
	}
	int distance = (opponent_position - player_position + 5) % 5;

	if (distance == 1)
	{
		return 1;
	}
	else if (distance == 2)
	{
		return 2;
	}
	else if (distance == 3)
	{
		return -2;
	}
	else
	{
		return -1;
	}
}
void create_deck(vector<Card *> &flux_deck)
{

	char values[5] = {'A', 'B', 'C', 'D', 'E'};

	string suits[5] = {
		"Mercury",
		"Venus",
		"Mars",
		"Jupiter",
		"Saturn"};

	for (int s = 0; s < 5; s++)
	{
		for (int v = 0; v < 5; v++)
		{
			for (int c = 0; c < 2; c++)
			{
				bool charge = (c == 0);

				Card *theCard = new Card{
					values[v],
					suits[s],
					charge};

				flux_deck.push_back(theCard);
			}
		}
	}
}

void test_shuffle(vector<Card *> &flux_deck)
{
	// notice the two different ways of writing the values of the cards
	for (int i = 0; i < 5; i++)
	{
		cout << flux_deck[i]->value << " of " << (*flux_deck[i]).suit << " with a " << (*flux_deck[i]).charge << " charge" << endl;
	}
}

// we send in a vector of points - no need to return a value
void shuffle_cards(vector<Card *> &flux_deck)
{

	random_device rd;
	mt19937 gen(rd());

	shuffle(flux_deck.begin(), flux_deck.end(), gen);
}

// return the value for each card
char get_value()
{
	char values[5] = {'A', 'B', 'C', 'D', 'E'};
	int randomNum = rand() % 5;
	return values[randomNum];
}

// return the suit for each card
string get_suit()
{
	string suits[5] = {"Mercury", "Venus", "Mars", "Jupiter", "Saturn"};
	// Generate a random number between 0 and 4
	int randomNum = rand() % 5;
	return suits[randomNum];
}

// get the charge for each card
bool get_charge(int counter)
{
	bool theCharge;

	if (counter % 2 == 0)
	{
		theCharge = true;
	}
	else
	{
		theCharge = false;
	}
	return theCharge;
}