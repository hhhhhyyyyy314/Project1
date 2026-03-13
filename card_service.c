#include "model.h"

Card aCard[50];
int nCount = 0;

int addCard(Card card)
{
	aCard[nCount] = card;
	nCount++;
	return nCount;
}

Card* queryCard(const char* aName)
{
	int i;
	for (i = 0; i < nCount; i++) {
		if (strcmp(aCard[i].aName, aName) == 0) {
			return &aCard[i];
		}
	}
	return NULL;
}

