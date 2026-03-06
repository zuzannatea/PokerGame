#include "round.h"

void RoundState::updateMoney(int amount) { playerChips = amount; }
void RoundState::UpCommunityCard() { 
    if (revealedCommunity < 5) {
        revealedCommunity++;
    }
     }

RoundState ResetRound(std::mt19937& g) {
    return StartRound(g);
}

RoundState StartRound(std::mt19937& g) {
    RoundState state;
    state.revealedCommunity = 1;
    state.currentBet = 0;
    state.justBet = false;
    state.playerFolded = false;
    state.computerFolded = false;
    state.winner = 0;


    std::vector<Card> deck;
    for (int s = 0; s < 4; ++s) {
        for (int r = 0; r < 13; ++r) {
            deck.push_back(Card(static_cast<Suit>(s), static_cast<Rank>(r)));
        }
    }
    std::shuffle(deck.begin(), deck.end(), g);

    for (int i = 0; i < 5; ++i) {
        state.community[i] = deck[i];
    }

    state.playerHand[0] = deck[5];
    state.playerHand[1] = deck[6];

    state.computerHand[0] = deck[7];
    state.computerHand[1] = deck[8];

    //combine
    return state;

}
void FindResults(RoundState& state) {
    state.playerResult = ScoreHand(static_cast<Card*>(CombineCards(state.playerHand, state)));
    state.computerResult = ScoreHand(static_cast<Card*>(CombineCards(state.computerHand, state)));

    if (state.computerFolded) { state.winner = 1; }
    else if (state.playerFolded) { state.winner = -1; }
    else {
        state.winner = CompareHands(state.playerResult, state.computerResult);
    }
    return;

}
Card* CombineCards(Card* hand, RoundState state) {
    Card fullHand[7];
    for (int i = 0; i < 7; i++) {
        if (i < 2) {
            fullHand[i] = hand[i];
        }
        else {
            fullHand[i] = state.community[i];
        }
    }
    return fullHand;

}
//int ComputerDecision(RoundState& state) {
//    int compDecision = std::rand() % 10;
//    if (compDecision <= 4 && state.currentBet <= state.computerChips) {
//        state.computerChips -= state.currentBet;
//        state.pot += state.currentBet;
//        return 0;
//    }
//    else if (compDecision <= 8) {
//        int maxRaise = std::max(state.currentBet, state.computerChips);
//        int compNumber = std::rand() % maxRaise + 1;
//        state.computerChips -= compNumber;
//        state.pot += compNumber;
//        state.currentBet = compNumber;
//
//        return 1;
//    }
//    else {
//        return -1;
//    }
//}
