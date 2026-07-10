#pragma once
#include "data.h"
#include <fstream>

using namespace std;

string addExtension(const string& filename, bool isBinary);
bool hasExtension(const string& filename);
bool isBinaryExtension(const string& filename);
bool fileExists(const string& filename);
ofstream new_DB(const string& filename, bool isBinary);
bool remove_DB(const string& filename);
void save_DB(ofstream& out, DLList* List, bool isBinary);
void load_DB(const string& filename, DLList* List, bool isBinary, bool silent = false);
string getFileName();
int chooseFormat();
