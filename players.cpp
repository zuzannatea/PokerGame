#include "players.h"
#include "round.h"
bool BankRoll::TryBet(int amount) {
        if (amount <= m_amount) {
            m_amount = m_amount - amount;
            m_pot = m_pot + amount;
            return true;
        }
        else {
            return false;
        }
    }
void BankRoll::Reset() {
        m_amount = 1000; m_pot = 0;
    }
int BankRoll::ShowPot() {
        return m_pot;
    }
int BankRoll::ShowAmount() const {
        return m_amount;
    }
int BankRoll::m_pot = 0;
void BankRoll::CollectPot() {
    m_amount += m_pot;
    m_pot = 0;
}





BetDecision AIPlayer::MakeDecision(RoundState& state)
{
    ScoredHand scored = ScoreHand(static_cast<Card*>(CombineCards(state.computerHand, state)));

    //pick strengtg based on hand category
    float baseStrength = 0.0f;
    switch (scored.hand) {
    case Hand::highcard:
        baseStrength = 0.1f; break;
    case Hand::pair:
        baseStrength = 0.2f; break;
    case Hand::twopair:
        baseStrength = 0.35f; break;
    case Hand::threeofakind:
        baseStrength = 0.5f; break;
    case Hand::straight:
        baseStrength = 0.65f; break;
    case Hand::flush:
        baseStrength = 0.75f; break;
    case Hand::fullhouse:
        baseStrength = 0.85f; break;
    case Hand::fourofakind:
        baseStrength = 0.95f; break;
    case Hand::straightflush:
        baseStrength = 0.98f; break;
    case Hand::royalflush:
        baseStrength = 1.0f; break;
    }

    float kickerBonus = 0.0f;
    if (!scored.cards.empty()) {
        int highest = static_cast<int>(scored.cards[0].rank);
        kickerBonus = (highest / 12.0f) * 0.05f;
        //12 bc ace is 12 >-> ace is a bonus of 1.0 but then scale it down
    }

    float strength = baseStrength + kickerBonus;

    int revealed = state.revealedCommunity;
    float stageMultiplier = 1.0f;
    if (revealed == 0) stageMultiplier = 0.7f;
    if (revealed == 3) stageMultiplier = 1.0f;
    if (revealed == 4) stageMultiplier = 1.2f;
    if (revealed == 5) stageMultiplier = 1.4f;

    strength *= stageMultiplier;
    if (strength > 1.0f) { strength = 1.0f; }
    //clamp^^^^
    float riskFactor = state.currentBet / static_cast<float>(m_bankRoll.ShowAmount());
    strength -= riskFactor * 0.15f;
    //based on how much money in account vs bet seriousness
    if (strength < 0.0f) { strength = 0.0f; }

    float r = static_cast<float>(rand()) / RAND_MAX;
    //BETTR AY OF RANDOMING

    //formula for ranodm minmax value min + rand() % (max - min + 1)
    int callAmount = state.currentBet;
    int availableMoney = m_bankRoll.ShowAmount();
    if (callAmount > availableMoney) { return { Bet::Fold, 0 }; }

    int raiseSmall = callAmount + (10 + rand() % 21);
    int raiseMedium = callAmount + (40 + rand() % 21);
    raiseSmall = std::min(raiseSmall, availableMoney);
    raiseMedium = std::min(raiseMedium, availableMoney);
    int allIn = availableMoney;

    if (strength < 0.2f) {
        if (r < 0.2f)
            return { Bet::Fold, 0 };
        else
            return { Bet::Check, callAmount };
    }
    if (strength < 0.55f) {
        if (r < 0.7f)
            return { Bet::Check, callAmount };
        else
            return { Bet::Raise, raiseSmall };
    }
    if (strength < 0.8f) {
        return { Bet::Raise, raiseMedium };
    }
    else{
        return { Bet::Raise, raiseSmall };

    }
    if (r < 0.3f)
        return { Bet::Raise, allIn };
    else
        return { Bet::Raise, raiseMedium };
}
