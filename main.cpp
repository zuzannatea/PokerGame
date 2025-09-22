#include <iostream>
#include <algorithm>
#include <list>
#include <optional>
#include <vector>

enum class Suit { club, spade, diamond, heart };
enum class Rank { two, three, four, five, six, seven, eight, nine, ten, jack, queen, king, ace };
enum class Hand { highcard, pair, twopair, threeofakind, straight, flush, fullhouse, fourofakind, straightflush, royalflush };


class Card {
public:
    Suit suit;
    Rank rank;
    Card(Suit suit, Rank rank) {
        this->rank = rank;
        this->suit = suit;
    }
private:
};


struct Result {
    std::vector<Card> cards;
    Hand hand;
};

int CalcValue(Card* hand) {
    int value = 0;
    for (int i = 0; i < 5; i++) {
        value = value + static_cast<int>(hand[i].rank);
    }
    return value;
}

struct FlushInfo {
    std::vector<Card> cards;
};

std::optional<FlushInfo> CheckFlush(Card* hand) {
    bool flushFound = false;

    std::vector<Card> vector_hand;
    for (int i = 0; i < 3; i++) {
        vector_hand.emplace_back(hand[0]);
        int counter = 1;
        Suit suit = hand[i].suit;
        for (int j = i + 1; j < 7 - i; j++) {
            if (hand[j].suit == suit) {
                counter++;
                vector_hand.emplace_back(hand[j]);
            }
        }
        if (counter >= 5) {
            flushFound = true;
        }
        else {
            counter = 1;
            std::vector<Card> vector_hand;
        }
    }
    if (flushFound) {
        return FlushInfo{ vector_hand };
    }
    else {
        return std::nullopt;
    }
}

struct StraightInfo {
    std::vector<Card> cards;
};

struct {
    bool operator()(Card a, Card b) const { return static_cast<int>(a.rank) > static_cast<int>(b.rank); }
}
rankSort;


std::optional<StraightInfo> CheckStraight(Card* hand) {
    //std::vector<Card> numCards(hand, hand + sizeof(hand) / sizeof(hand[0]));
    //konstruktor?? ^^^^^^^^^^^ size of czemu az tyle
    std::vector<Card> numCards(7);
    for (int i = 0; i < 7; i++) {
        numCards[i] = hand[i];
    }
    std::sort(numCards.begin(), numCards.end(), rankSort);

    for (int i = 0; i < 3; i++) {
        int counter = 1;
        std::vector<Card> vector_hand(5);
        vector_hand.emplace_back(numCards[i]);
        int j = i;
        while (j < 6 - i) {
            if ((static_cast<int>(numCards[j].rank) - 1 == static_cast<int>(numCards[j + 1].rank)) || (static_cast<int>(numCards[j].rank) == 12 && static_cast<int>(numCards[j + 1].rank) == 0)) {
                counter++;
                vector_hand.emplace_back(numCards[j + 1]);
                j++;
            }
            else {
                break;
            }
        }
        if (counter == 5) {
            return StraightInfo{ vector_hand };
        }
    }
    return std::nullopt;
}


struct OfAKindInfo {
    std::vector<Card> cards;
    Hand hand;
};

struct {
    bool operator()(std::vector<Card> a, std::vector<Card> b) const { return static_cast<int>(a.size()) > static_cast<int>(b.size()); }
}
vectorSort;


std::optional<OfAKindInfo> CheckOfAKind(Card* hand) {
    std::vector<Card> numCards(7);
    //std::vector<Card> numCards(hand, hand + sizeof(hand) / sizeof(hand[0]));
    for (int i = 0; i < 7; i++) {
        numCards[i] = hand[i];
    }
    std::sort(numCards.begin(), numCards.end(), rankSort);

    std::vector<Card> vector_hands(5);
    std::vector<std::vector<Card>> vector_groups(5);


    for (int i = 0; i < 3; i++) {
        std::vector<Card> placeholder_hand(7);
        placeholder_hand.emplace_back(numCards[i]);
        Rank rank = numCards[i].rank;
        for (int j = i + 1; j < 7 - i; j++) {
            if (numCards[j].rank == rank) {
                placeholder_hand.emplace_back(numCards[j]);
                numCards.erase(numCards.begin() + j);
                j++;
            }
        }
        vector_groups.emplace_back(placeholder_hand);
    }
    std::sort(vector_groups.begin(), vector_groups.end(), vectorSort);

    if (vector_groups[0].size() <= 1) {
        return std::nullopt;
    }
    int balance = 5;
    int i = 0;
    Hand mainHand;
    Hand backupHand = Hand::highcard;

    while (balance > 0 and i < 7) {
        if (balance - vector_groups[i].size() > 0) {
            if (vector_groups[i].size() == 4) {
                mainHand = Hand::fourofakind;
            }
            else if (vector_groups[i].size() == 3) {
                mainHand = backupHand = Hand::threeofakind;
            }
            else if (vector_groups[i].size() == 2) {
                if (backupHand == Hand::threeofakind) {
                    mainHand = Hand::fullhouse;
                }
                else if (backupHand == Hand::pair) {
                    mainHand = Hand::twopair;
                }
                else {
                    mainHand = backupHand = Hand::pair;
                }
            }
            vector_hands.insert(vector_hands.end(), vector_groups[i].begin(), vector_groups[i].end());
        }
        i++;
    }
    return OfAKindInfo{ vector_hands,mainHand };
}


Result ScoreHand(Card* hand) {
    Hand result = Hand::highcard;
    std::optional<FlushInfo> flushInfo = CheckFlush(hand);
    std::optional<StraightInfo> straightInfo = CheckStraight(hand);
    std::optional<OfAKindInfo> ofAKindInfo = CheckOfAKind(hand);

    std::vector<Card> numCards(7);
    //std::vector<Card> numCards(hand, hand + sizeof(hand) / sizeof(hand[0]));
    for (int i = 0; i < 7; i++) {
        numCards[i] = hand[i];
    }


    if (flushInfo && straightInfo) {
        if (flushInfo.cards == straightInfo.cards) {
            if (CalcValue(hand) >= 50) {
                return Result{ numCards, Hand::royalflush };
            }
        }
    }

}

int main()
{
    Card e(Suit::spade, Rank::eight);
    Card e2(Suit::spade, Rank::ace);
    Card e3(Suit::spade, Rank::two);
    Card e4(Suit::spade, Rank::three);
    Card e5(Suit::spade, Rank::four);
    Card e6(Suit::spade, Rank::five);
    Card e7(Suit::spade, Rank::two);

    Card ee(Suit::spade, Rank::eight);
    Card ee2(Suit::heart, Rank::ten);
    Card ee3(Suit::diamond, Rank::jack);
    Card ee4(Suit::club, Rank::queen);
    Card ee5(Suit::diamond, Rank::king);
    Card ee6(Suit::heart, Rank::ace);
    Card ee7(Suit::spade, Rank::two);

    //std::cout << IsPair(e,e2) << std::endl;

    Card tablica[] = { e,e2,e3,e4,e5,e6,e7 };
    Card tablica2[] = { ee,ee2,ee3,ee4,ee5,ee6,ee7 };

    ScoreHand(tablica);
    Card* tablices[2] = { tablica, tablica2 };
    //std::cout << MaxNumOfSameSuitCards(tablica);
    //std::cout << static_cast<int>(ScoreHand(tablica));
    //Card* input = CompareHands(tablices, 2);
   // for (int i = 0; i < 7; i++){
     //   std::cout << static_cast<int>(input[i].rank);
       // std::cout << static_cast<int>(input[i].suit) << std::endl;
   // }
    //std::cout << IsStraight(tablica);


    //return 0;
}


//what is auto
//why is std::list different from list
//sort :(((