#pragma once
enum class Bet { Check, Raise, Fold };

struct RoundState;

struct BetDecision {
    Bet bet;
    int amount;
};

class BankRoll {
public:
    bool TryBet(int amount);
    void Reset();
    int ShowPot();
    int ShowAmount() const;
    void CollectPot();

protected:
    int m_amount = 1000;
    static int m_pot;
};

class Player {

public:
    BankRoll m_bankRoll;
};

class AIPlayer : public Player {
public:
    BetDecision MakeDecision(RoundState& state);
};
