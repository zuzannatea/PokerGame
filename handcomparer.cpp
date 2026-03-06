#include "handcomparer.h"

int CompareHands(const ScoredHand& h1, const ScoredHand& h2) {
	if (h1.hand != h2.hand) {
		int h1int = static_cast<int>(h1.hand);
		int h2int = static_cast<int>(h2.hand);
		return h1int > h2int ? 1 : -1;
	}
	for (int i = 0; i < h1.cards.size(); ++i) {
		int r1 = static_cast<int>(h1.cards[i].rank);
		int r2 = static_cast<int>(h2.cards[i].rank);
		if (r1 > r2) return 1;
		if (r1 < r2) return -1;
	}

	return 0;

}