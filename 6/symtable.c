/****************************************
 * C-ploration for CS 271
 *
 * [NAME] Tyler Silva
 * [TERM] FALL 2026
 *
 ****************************************/
#include "symtable.h"

Symbol *hashArray[SYMBOL_TABLE_SIZE];

int hash(char *str) {
	unsigned long hash = 5381;
	int c;

	while ((c = *str++)) {
		hash = ((hash << 5) + hash) + c;
	}

	return hash % SYMBOL_TABLE_SIZE;
}

Symbol *symtable_find(char *key) {
	int hashIndex = hash(key);

	while (hashArray[hashIndex] != NULL) {
		if (hashArray[hashIndex]->name != NULL
				&& strcmp(hashArray[hashIndex]->name, key) == 0) {
			return hashArray[hashIndex];
		}
		++hashIndex;
		hashIndex %= SYMBOL_TABLE_SIZE;
	}

	return NULL;
}

void symtable_insert(char *key, hack_addr addr) {
	Symbol *item = (Symbol *) malloc(sizeof(Symbol));
	item->name = strdup(key);
	item->addr = addr;

	int hashIndex = hash(key);

	while (hashArray[hashIndex] != NULL && hashArray[hashIndex]->name != NULL) {
		++hashIndex;
		hashIndex %= SYMBOL_TABLE_SIZE;
	}

	hashArray[hashIndex] = item;
}

void symtable_display_table() {
	int i = 0;

	for (i = 0; i < SYMBOL_TABLE_SIZE; i++) {
		if (hashArray[i] != NULL) {
			printf(" (%s,%d)", hashArray[i]->name, hashArray[i]->addr);
		} else {
			printf(" ~~ ");
		}
	}

	printf("\n");
}

void symtable_print_labels() {
	int i = 0;
	for (i = 0; i < SYMBOL_TABLE_SIZE; i++) {
		if (hashArray[i] != NULL) {
			printf("{%s,%d}\n", hashArray[i]->name, hashArray[i]->addr);
		}
	}
}
