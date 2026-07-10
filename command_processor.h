#pragma once
#include "data.h"

using namespace std;

int selectMenu();
int selectDatabaseMenu();
bool processCommand(int sel, DLList* list);
bool processDatabaseCommand(int sel, DLList* list);
