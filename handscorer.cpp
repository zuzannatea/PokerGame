#include "handscorer.h"
#include <algorithm>
#include <map>
#include <functional>

namespace {
    struct RankSort {
        bool operator()(const Card& a, const Card& b) const {
            return static_cast<int>(a.rank) > static_cast<int>(b.rank);
        }
    } rankSort;
}

Card::Card(Suit suit, Rank rank) {
    this->rank = rank;
    this->suit = suit;
}

int CalcValue(const Card* hand) {
    int value = 0;
    for (int i = 0; i < 5; i++) {
        value = value + static_cast<int>(hand[i].rank);
    }
    return value;
}

//=================================CHEC K FLUSH
std::optional<FlushInfo> CheckFlush(const Card* hand)
{
    std::map<Suit, std::vector<Card>> suits;
    //check unordered map

    for (int i = 0; i < 7; ++i)
        suits[hand[i].suit].push_back(hand[i]);

    for (auto& [suit, cards] : suits) {
        if (cards.size() >= 5)
            return FlushInfo{ cards };
    }
    return std::nullopt;
}


//=================================CHECK STRAIGHT
std::optional<StraightInfo> CheckStraight(const Card* hand) {
    std::map<int, Card> rankMap;
    for (int i = 0; i < 7; i++) {
        int rankValue = static_cast<int>(hand[i].rank);
        if (rankMap.find(rankValue) == rankMap.end()) {
            rankMap[rankValue] = hand[i];
        }
    }
    std::vector<int> ranks;
    for (auto& pair : rankMap) {
        ranks.push_back(pair.first);
        //i only need pairfirst
    }
    std::reverse(ranks.begin(), ranks.end());
    //reversed -> VECTOR bc i cant 

    for (int i = 0; i + 4 < ranks.size(); i++) {
        bool isStraight = true;
        for (int j = 0; j < 4; j++) {
            if (ranks[i + j] - 1 != ranks[i + j + 1]) {
                isStraight = false;
                break;
            }
        }
        if (isStraight) {
            std::vector<Card> straight;
            for (int j = 0; j < 5; j++) {
                straight.push_back(rankMap[ranks[i + j]]);

            }
            return StraightInfo{ straight };
        }
    }
    if (rankMap.count(12) && rankMap.count(0) && rankMap.count(1) && rankMap.count(2) && rankMap.count(3)){
        std::vector<Card> straight = { rankMap[0], rankMap[1], rankMap[2], rankMap[3], rankMap[12] };
        return StraightInfo{ straight };
    }

    return std::nullopt;
}

//=================================CHECK OF A KIND
OfAKindInfo CheckOfAKind(const Card* hand) {
    std::map<Rank, std::vector<Card>> ranks;
    //check unordered map

    for (int i = 0; i < 7; ++i) {
        ranks[hand[i].rank].push_back(hand[i]);
    }

    std::vector<std::vector<Card>> groups;
    for (auto& [rank, cards] : ranks) {
        groups.push_back(cards);
    }
    std::sort(groups.begin(), groups.end(), [](const std::vector<Card>& a, const std::vector<Card>& b) {
        return a.size() > b.size();
    });
    //comparator 
    //lambda bitcvf]
    //const& so we leave vectors alone
    //take in card a card b, return a biggetr than b, what we did in rankSort


    Hand foundKind = Hand::highcard;
    std::vector<Card> foundCards;
    if (groups[0].size() == 4) {
        foundKind = Hand::fourofakind;
        foundCards = groups[0];
    }
    else if (groups[0].size() == 3 && groups[1].size() >= 2) {
        foundKind = Hand::fullhouse;
        foundCards.insert(foundCards.end(), groups[0].begin(), groups[0].end());
        foundCards.insert(foundCards.end(), groups[1].begin(), groups[1].end());
    }
    else if (groups[0].size() == 3) {
        foundKind = Hand::threeofakind;
        foundCards = groups[0];
    }
    else if (groups[0].size() == 2 && groups[1].size() == 2) {
        foundKind = Hand::twopair;
        foundCards.insert(foundCards.end(), groups[0].begin(), groups[0].end());
        foundCards.insert(foundCards.end(), groups[1].begin(), groups[1].end());
    }
    else if (groups[0].size() == 2) {
        foundKind = Hand::pair;
        foundCards = groups[0];
    }
    else {
        foundCards = groups[0];
    }

    return OfAKindInfo{ foundCards,foundKind };
}



//=================================SCORE HAND
ScoredHand ScoreHand(const Card* hand) {
    std::optional<FlushInfo> flushInfo = CheckFlush(hand);
    std::optional<StraightInfo> straightInfo = CheckStraight(hand);
    OfAKindInfo ofAKindInfo = CheckOfAKind(hand);
    if (flushInfo && straightInfo) {
        const std::vector<Card>& flushCards = flushInfo.value().cards;
        const std::vector<Card>& straightCards = straightInfo.value().cards;
        bool isStraightFlush = true;

        //if all flush cards are the same as straight cards
        for (int i = 0; i < straightCards.size(); i++) {
            bool found = false;
            for (int j = 0; j < flushCards.size(); j++) {
                if (flushCards[j].rank == straightCards[i].rank) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                isStraightFlush = false;
                break;
            }
        }
        if (isStraightFlush) {
            Rank royalRanks[5] = { Rank::ace, Rank::king, Rank::queen, Rank::jack, Rank::ten };
            bool isRoyal = true;
            for (int i = 0; i < 5; i++) {
                if (straightCards[i].rank != royalRanks[i]) {
                    //again, if all straight cards are flush royal edition
                    isRoyal = false;
                    break;
                }
            }
            if (isRoyal) { 
                return ScoredHand{straightCards , Hand::royalflush };
            }
            return ScoredHand{ straightCards , Hand::straightflush };


        }
    }
    if (flushInfo) {
        std::vector<Card> sortedFlush = flushInfo->cards;
        std::sort(sortedFlush.begin(), sortedFlush.end(), rankSort);
        //DONT REMOVE for scoring 
        return ScoredHand{ std::vector<Card>(sortedFlush.begin(), sortedFlush.end()), Hand::flush };
    }

    if (straightInfo) {
        return ScoredHand{straightInfo->cards, Hand::straight};
    }

    return ScoredHand{ ofAKindInfo.cards,ofAKindInfo.hand };

}