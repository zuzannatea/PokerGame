#include "utils.h"


std::string SuitToString(Suit s) {
    switch (s) {
    case Suit::spade:
        return "Spades";
    case Suit::heart:
        return "Hearts";
    case Suit::diamond:
        return "Diamonds";
    case Suit::club:
        return "Clubs";
    default:
        return "Unknown";
    }
}

std::string RankToString(Rank r) {
    switch (r) {
    case Rank::two:
        return "Two";
    case Rank::three:
        return "Three";
    case Rank::four:
        return "Four";
    case Rank::five:
        return "Five";
    case Rank::six:
        return "Six";
    case Rank::seven:
        return "Seven";
    case Rank::eight:
        return "Eight";
    case Rank::nine:
        return "Nine";
    case Rank::ten:
        return "Ten";
    case Rank::jack:
        return "Jack";
    case Rank::queen:
        return "Queen";
    case Rank::king:
        return "King";
    case Rank::ace:
        return "Ace";
    default:
        return "Unknown";
    }
}
std::string HandToString(Hand h) {
    switch (h) {
    case Hand::highcard:
        return "High Card";
    case Hand::pair:
        return "Pair";
    case Hand::twopair:
        return "Two Pair";
    case Hand::threeofakind:
        return "Three of a Kind";
    case Hand::straight:
        return "Straight";
    case Hand::flush:
        return "Flush";
    case Hand::fullhouse:
        return "Full House";
    case Hand::fourofakind:
        return "Four of a Kind";
    case Hand::straightflush:
        return "Straight Flush";
    case Hand::royalflush:
        return "Royal Flush";
    default:
        return "Unknown Hand";
    }
}
