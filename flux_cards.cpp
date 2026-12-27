
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <algorithm>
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
void test_shuffle(vector<Card *> &flux_deck);
void play_game(vector<Card *> &flux_deck);

int get_card_value(char card_value);
int adjust_card_value(int value, int round_number);
int compare_suits(string player_suit, string opponent_suit);

int main()
{
	srand(time(0));

	vector<Card *> flux_deck;

	create_deck(flux_deck);

	cout << "Total cards: " << flux_deck.size() << endl;

	cout << "\nBefore Shuffle" << endl;
	test_shuffle(flux_deck);

	shuffle_cards(flux_deck);

	cout << "\nAfter Shuffle" << endl;
	test_shuffle(flux_deck);

	play_game(flux_deck);

	// Release dynamically allocated memory
	for (Card *card : flux_deck)
	{
		delete card;
	}

	return 0;
}

void play_game(vector<Card *> &flux_deck)
{
	int round_number = 1;

	int computer_score = 0;
	int human_score = 0;

	int deck_index = 0;
	while (deck_index + 1 < flux_deck.size())
	{

		Card *computer_card = flux_deck[deck_index];
		Card *human_card = flux_deck[deck_index + 1];

		int computer_value = get_card_value(computer_card->value);
		int human_value = get_card_value(human_card->value);

		// STAGE 1: Value Adjustment

		computer_value = adjust_card_value(computer_value, round_number);
		human_value = adjust_card_value(human_value, round_number);

		cout << "\nRound: " << round_number << endl;

		cout << "\nSTAGE 1: Value Adjustment" << endl;

		cout << "Computer adjusted value: " << computer_value << endl;
		cout << "Human adjusted value: " << human_value << endl;

		bool computer_out = (computer_value < 1 || computer_value > 5);
		bool human_out = (human_value < 1 || human_value > 5);

		if (computer_out && human_out)
		{
			cout << "Draw! Both cards are outside the valid range." << endl;
		}
		else if (computer_out)
		{
			cout << "Human wins! Computer card is outside the valid range." << endl;
			human_score++;
		}
		else if (human_out)
		{
			cout << "Computer wins! Human card is outside the valid range." << endl;
			computer_score++;
		}
		else
		{
			// STAGE 2: Suit Comparison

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
				computer_score++;
			}
			else if (human_value > computer_value)
			{
				cout << "Human wins the round!" << endl;
				human_score++;
			}
			else
			{
				cout << "Both cards have equal values." << endl;

				if (computer_card->charge == human_card->charge)
				{
					cout << "Both charges are equal. The round is a draw!" << endl;
					cout << "Each player receives one point." << endl;

					computer_score++;
					human_score++;
				}
				else if (round_number % 2 == 1)
				{
					// Odd round: Negative charge wins

					if (!computer_card->charge)
					{
						cout << "Computer wins with Negative charge!" << endl;
						computer_score++;
					}
					else
					{
						cout << "Human wins with Negative charge!" << endl;
						human_score++;
					}
				}
				else
				{
					// Even round: Positive charge wins

					if (computer_card->charge)
					{
						cout << "Computer wins with Positive charge!" << endl;
						computer_score++;
					}
					else
					{
						cout << "Human wins with Positive charge!" << endl;
						human_score++;
					}
				}
			}
		}

		// SCOREBOARD

		cout << "\n========= SCOREBOARD ==========" << endl;
		cout << "Computer Score: " << computer_score << endl;
		cout << "Human Score: " << human_score << endl;
		deck_index += 2;
		round_number++;
		cout << "==================================" << endl;
	}
	// FINAL GAME RESULT

	cout << "\n=========FINAL RESULT============" << endl;

	if (computer_score > human_score)
	{
		cout << "Computer wins the game!" << endl;
	}
	else if (human_score > computer_score)
	{
		cout << "Human wins the game!" << endl;
	}
	else
	{
		cout << "The game is a draw!" << endl;
	}

	cout << "Final Computer Score: " << computer_score << endl;
	cout << "Final Human Score: " << human_score << endl;
}

int get_card_value(char the_card_value)
{
	int int_value = 0;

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
	for (int i = 0; i < 5; i++)
	{
		cout << flux_deck[i]->value
			 << " of " << flux_deck[i]->suit
			 <<" with a "
			 << (flux_deck[i]->charge ? "Positive" : "Negative")
			 << " charge" << endl;
			 
	}
}

void shuffle_cards(vector<Card *> &flux_deck)
{
	random_device rd;
	mt19937 gen(rd());

	shuffle(flux_deck.begin(), flux_deck.end(), gen);
}

char get_value()
{
	char values[5] = {'A', 'B', 'C', 'D', 'E'};

	int randomNum = rand() % 5;

	return values[randomNum];
}

string get_suit()
{
	string suits[5] = {
		"Mercury",
		"Venus",
		"Mars",
		"Jupiter",
		"Saturn"};

	int randomNum = rand() % 5;

	return suits[randomNum];
}

bool get_charge(int counter)
{
	return (counter % 2 == 0);
}
