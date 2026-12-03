#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "../include/HashSet.h"
using namespace std;

HashSet* findSet(SetWrapper* head, const string& name) {
    SetWrapper* cur = head;
    while (cur) {
        if (cur->name == name) return cur->set;
        cur = cur->next;
    }
    return nullptr;
}

SetWrapper* addSet(SetWrapper* head, const string& name, HashSet* set) {
    SetWrapper* new_node = new SetWrapper(name, set);
    new_node->next = head;
    return new_node;
}

int main(int argc, char** argv) {
    string file = "set.data", query = "";
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        if (arg == "--file" && i + 1 < argc) file = argv[++i];
        else if (arg == "--query" && i + 1 < argc) query = argv[++i];
    }

    SetWrapper* sets_head = nullptr;

    ifstream in(file);
    if (in) {
        string line;
        while (getline(in, line)) {
            if (line.empty()) continue;
            istringstream iss(line); 
            string t, n; 
            int sz;
            iss >> t >> n >> sz;
            if (t == "SET") { 
                HashSet* s = new HashSet(); 
                s->load(iss, sz); 
                sets_head = addSet(sets_head, n, s); 
            }
        }
    }

    if (!query.empty()) {
        istringstream iss(query); 
        string cmd, name, val; 
        iss >> cmd >> name;
        HashSet* target_set = findSet(sets_head, name);

        if (cmd == "SETADD") { 
            iss >> val; 
            if (!target_set) { 
                target_set = new HashSet(); 
                sets_head = addSet(sets_head, name, target_set); 
            }
            target_set->add(val); 
            cout << val << "\n"; 
        } 
        else if (cmd == "SETDEL") { 
            iss >> val; 
            if (target_set && target_set->remove(val)) cout << "OK\n"; 
            else cout << "ERROR\n"; 
        } 
        else if (cmd == "SET_AT") { 
            iss >> val; 
            if (target_set && target_set->contains(val)) cout << "TRUE\n"; 
            else cout << "FALSE\n"; 
        }

        ofstream out(file);
        SetWrapper* cur = sets_head;
        while (cur) {
            out << "SET " << cur->name << " ";
            cur->set->save(out);
            out << "\n";
            cur = cur->next;
        }
    }

    SetWrapper* cur = sets_head;
    while (cur) {
        SetWrapper* temp = cur;
        cur = cur->next;
        delete temp->set;
        delete temp;
    }

    return 0;
}