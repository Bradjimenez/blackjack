#include <iostream>
#include <string>
#include <limits>
#include <vector>
#include <random>
#include <algorithm>

using namespace std;


// write enum class suit with four values	** DONE
// write the card class: const int rank, const suit suit, constructor, a getter or two	** DONE
// write operator << for suit (and maybe card itself, so std::cout << card prints something like 10 of hearts
// in main, create a few card objects by hand and print them - confirm looks right

enum class Rank { Two, Three, Four, Five, Six, Seven, Eight, Nine, Ten, Jack, Queen, King, Ace };
enum class Suit { Hearts, Diamonds, Clubs, Spades };
enum class Choice {Hit, Stand};

ostream& operator<<(ostream &os, const Suit &s) {
	switch (s) {
		case Suit::Hearts:		os << "Hearts";		break;
		case Suit::Diamonds:	os << "Diamonds";	break;
		case Suit::Clubs:		os << "Clubs";		break;
		case Suit::Spades:		os << "Spades";		break;
	}
	return os;
}



int RankValue(Rank r) {

	switch (r) {
		case Rank::Jack:
		case Rank::Queen:
		case Rank::King:
			return 10;
		case Rank::Ace:
			return 11;
		default:
			return static_cast<int>(r) + 2;
	}
}


ostream& operator<<(ostream& os, const Rank &r) {
	switch (r) {
		case Rank::Jack:	os << "Jack";	break;
		case Rank::Queen:	os << "Queen";	break;
		case Rank::King:	os << "King";	break;
		case Rank::Ace:		os << "Ace";	break;
		default:			os << RankValue(r); break;
	}
	return os;
}






class Card {

	Rank rank;
	Suit suit;

public:
	Card(Rank r, Suit s) : rank(r), suit(s) {}
	Rank GetRank() const { return rank; }
	Suit GetSuit() const { return suit; }
};

ostream& operator<<(ostream& os, const Card& c) {
	os << c.GetRank() << " of " << c.GetSuit();
	return os;
}

// Deck
// 1) create vector of Cards											DONE
// 2) create method to populate all 52 Combinations of Rank x Suit		DONE
// 3) create a shuffle method											
// 4) create a deal method that removes and returns one card

class Deck {

	std::vector<Card> cards;

	public:
			
		Deck() {
			cards.reserve(52);	// Allocate memory for 52 items in card vector
			for (int s = 0; s < 4; s++) {
				for (int r = 0; r < 13; r++) {
					cards.push_back(Card(static_cast<Rank>(r), static_cast<Suit>(s)));
				}
			}
		}
		
		void showDeck() const {
			cout << "\nCurrent Deck:\n";
			for (const Card& card : cards) {
				cout << card.GetRank() << " of " << card.GetSuit() << endl;
			}
		}

		void shuffle() {
			static std::mt19937 rng(std::random_device{}());
			std::shuffle(cards.begin(), cards.end(), rng);
		}

		Card dealCard() {
			if (cards.empty())
				throw std::runtime_error("Deck is empty\n");

			Card cardDealt = cards.back();
			cards.pop_back();
			return cardDealt;
		}

		int remainingCards() const {
			return static_cast<int>(cards.size());
		}

		bool isEmpty() const{
			return cards.empty();
		}

};

class Hand {

	std::vector<Card> cards;

	public:

		Hand() {
			cards.reserve(12);	// max amount of cards before bust: 1+1+1+1+2+2+2+2+3+3+3+3
		}

		void addCard(const Card& c) {
				cards.push_back(c);
		}

		
		void checkHand() const {
			for (const Card& card : cards) {
				cout << card.GetRank() << " of " << card.GetSuit() << endl;
			}
		}
		

		int getValue() const {

			int value{ 0 };
			int aceCount{ 0 };


			// read each card and add up the values of the Hand
			// count how many Aces in hand, add ace values after reading entire hand
			for (const Card &card : cards) {
				if (card.GetRank() == Rank::Ace) {
					aceCount += 1;
					value += 11;
				}
				else {
					value += (RankValue(card.GetRank()));
				}
				
			}

			while (value > 21 && aceCount > 0) {
				value -= 10;
				aceCount -= 1;
			}

			return value;

		}

};



// Player
  // holds a Hand, probably a chip balance (for the betting loop later)
class Player {
	int id;
	Hand hand;
	double chipBalance = 100;
	
	public:
		Player(int playerID) : id(playerID) {}

		double getChipBalance() const{
			return chipBalance;
		}

		int getHandValue() const {
			return hand.getValue();
		}

		void dealInitialHand(Deck& deck) {
			hand.addCard(deck.dealCard());
			hand.addCard(deck.dealCard());
		}

		void checkHand() const {
			
			cout << "\nPlayer " << id << " hand: \n";
			hand.checkHand();
			cout << "Current Hand Value: " << getHandValue() << "\n";
			
			cout << "\n";
		}

		void takeTurn(Deck &deck) {
			cout << "\nPlayer " << id << "'s turn\n";
			
			bool playersTurn{ true };
			int choice{ -1 };

			while (playersTurn) {
				checkHand();

				// check for bust
				if (hand.getValue() > 21) {
					cout << "\nover 21! Bust! Player loses round!\n";
					playersTurn = false;
					break;
				}

				// ask player to Hit or Stand
				while (true) {
					cout << "\nChoose the following then press ENTER\n";
					cout << "0: Hit\n";
					cout << "1: Stand\n";

					if (cin >> choice && (choice == 0 || choice == 1)) {
						cin.clear();
						cin.ignore(numeric_limits<streamsize>::max(), '\n');
						
						break;
					}
					else {
						cin.clear();
						cin.ignore(numeric_limits<streamsize>::max(), '\n');

						cout << "Invalid input, Must either type 0 or 1, then press ENTER Key.\n";
					}

				}

				// if hit
				if (choice == 0) {
					hand.addCard(deck.dealCard());
				}
				// if stand
				else {
					cout << "\nEnd of Player " << id << "'s turn.\n";
					playersTurn = false;
					break;
				}

			}
		}
};

// Dealer
  // hold a Hand, plus one behavior -- a fixed rule for hit-vs-stand (standard rule: hit while (getValue() < 17, stand otherwise)
class Dealer {
	
	Hand hand;

public:


	void dealInitialHand(Deck& deck) {
		hand.addCard(deck.dealCard());
		hand.addCard(deck.dealCard());
	}

	void checkHand() const {

		cout << "\nDealer hand: \n";
		hand.checkHand();
		cout << "Current Hand Value: " << getHandValue() << "\n";
		cout << "\n";
	}

	bool shouldHit() const {
		return hand.getValue() < 17;
	}

	int getHandValue() const {
		return hand.getValue();
	}


	void takeTurn(Deck & deck) {
		cout << "\nDealer's turn\n";

		bool dealersTurn{ true };

		while (dealersTurn) {
			checkHand();

			// check for bust
			if (hand.getValue() > 21) {
				cout << "\nover 21! Bust! Dealer loses round! Player Wins!\n";
				dealersTurn = false;
				break;
			}
						
			if (shouldHit()) {
				hand.addCard(deck.dealCard());
			}
			else {
				cout << "Dealer Stands\n";
				
				dealersTurn = false;
				break;
			}
		}
		
	}

};

class Game {
	// Own the deck, player, and dealer, so that main() does not hold them
	// Set things up in its constructor so a round is ready to play
	// Run one fullround from a signel method: deal, show hands, player's turn, dealers turn if needed, then announce the result
	
	Player player;
	Dealer dealer;
	Deck deck;
	

public:
	Game() : player(1) { deck.shuffle(); };

	void playRound() {
		player.dealInitialHand(deck);
		player.checkHand();

		dealer.dealInitialHand(deck);
		dealer.checkHand();

		player.takeTurn(deck);

		if (player.getHandValue() > 21)
			cout << "Dealer Wins!\n";
		else
		{
			dealer.takeTurn(deck);

			if (dealer.getHandValue() > 21)
			{
				cout << "Player Wins!\n";
			}
			else
			{
				player.checkHand();
				dealer.checkHand();

				if (player.getHandValue() > dealer.getHandValue())
					cout << "Player Wins!\n";
				else if (player.getHandValue() < dealer.getHandValue())
					cout << "Dealer Wins!\n";
				else
					cout << "Push!\n";

			}

		}
			





	}

};



int main() {
	
	cout << "\ncreating cards\n\n";

	// Test Cards
	/*
	Card aceOfHearts{ Rank::Ace,Suit::Hearts };
	Card twoOfDiamonds{ Rank::Two, Suit::Diamonds };
	Card jackOfClubs{ Rank::Jack, Suit::Clubs };
	Card queenOfSpades{ Rank::Queen, Suit::Spades };
	Card kingOfHearts{ Rank::King, Suit::Hearts };
	*/


	Game game;
	game.playRound();




	//Deck deck;
	//deck.showDeck();
	//deck.shuffle();
	//deck.showDeck();


	/*
	Player player1(1);
	Dealer dealer;


	player1.checkHand();
	
	
	player1.dealInitialHand(deck);
	player1.checkHand();

	dealer.dealInitialHand(deck);
	dealer.checkHand();

	player1.takeTurn(deck);

	if (player1.getHandValue() > 21) {
		cout << "Dealer Wins!\n";
	}
	else {
		dealer.takeTurn(deck);
	}
	
	
	
	*/
	

	







	// for debug
	cout << "\nPress ENTER key to exit";
	cin.get();
	

	return 0;
}
