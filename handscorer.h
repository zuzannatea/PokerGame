#pragma once
#include <optional>
#include <vector>

enum class Suit { club, spade, diamond, heart };
enum class Rank { two, three, four, five, six, seven, eight, nine, ten, jack, queen, king, ace };
enum class Hand { highcard, pair, twopair, threeofakind, straight, flush, fullhouse, fourofakind, straightflush, royalflush };

//classes (class)
class Card {
public:
    Suit suit;
    Rank rank;

    Card(Suit suit, Rank rank);
    Card() = default;
};

//structs
struct Result {
    std::vector<Card> cards;
    Hand hand;
};
struct FlushInfo {
    std::vector<Card> cards;
};
struct StraightInfo {
    std::vector<Card> cards;
};
struct OfAKindInfo {
    std::vector<Card> cards;
    Hand hand;
};
struct ScoredHand {
    std::vector<Card> cards;
    Hand hand;

};



//functions
int CalcValue(const Card* hand);
std::optional<FlushInfo> CheckFlush(const Card* hand);
std::optional<StraightInfo> CheckStraight(const Card* hand);
OfAKindInfo CheckOfAKind(const Card* hand);
ScoredHand ScoreHand(const Card* hand);