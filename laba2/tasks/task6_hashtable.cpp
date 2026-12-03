#include <iostream>
#include <string>
#include <sstream>
#include "../include/HashTable.h"

using namespace std;

void demo_bloom_filter(const string& key, unsigned int bits, int hash_val) {
    bool bit_is_set = (bits & (1u << hash_val)) != 0;
    cout << "[Bloom Filter Check] Key: '" << key << "'\n";
    cout << "  Hash index in bit array (32 bits): " << hash_val << "\n";
    cout << "  Current bit value at index " << hash_val << " is: " << (bit_is_set ? "1" : "0") << "\n";
    if (!bit_is_set) {
        cout << "  -> Bit is 0. Element is DEFINITELY NOT in the table. Skipping memory search.\n";
    } else {
        cout << "  -> Bit is 1. Element MIGHT BE in the table. Proceeding to search...\n";
    }
}

void run_empirical_analysis() {
    HashTableChaining chain;
    HashTableCuckoo cuckoo;
    for (int i = 0; i < 50; i++) {
        string key = "key" + to_string(i);
        string val = "val" + to_string(i);
        
        chain.insert(key, val);
        
        string log;
        cuckoo.insert(key, val, log);
    }
    
    cout << "--- Chaining Method Results ---\n";
    cout << "Number of collisions (chains > 1): " << chain.collisions << "\n";
    cout << "Max chain length: " << chain.maxChainLength << "\n";
    cout << "Average chain length: " << (50.0 / chain.getCapacity()) << "\n";
    
    cout << "\n--- Cuckoo Hashing Results ---\n";
    cout << "Number of evictions (kicks): " << cuckoo.evictions << "\n";
    cout << "==================================================\n\n";
}

void print_menu() {
    cout << "\nAvailable commands:\n"
         << "  insert <key> <value> - add or update element\n"
         << "  get <key>            - retrieve element (shows Bloom Filter logic)\n"
         << "  remove <key>         - delete element\n"
         << "  print                - show table state\n"
         << "  analyze              - RUN EMPIRICAL ANALYSIS\n"
         << "  exit                 - quit program\n> ";
}

int main() {
    int choice;
    cout << "Select Hash Table Method:\n"
         << "1. Separate Chaining\n"
         << "2. Cuckoo Hashing\n> ";
    cin >> choice;
    cin.ignore();

    HashTableChaining* chain_table = nullptr;
    HashTableCuckoo* cuckoo_table = nullptr;

    if (choice == 1) {
        cout << "\n=== Chaining Method Selected ===\n";
        chain_table = new HashTableChaining();
    } else if (choice == 2) {
        cout << "\n=== Cuckoo Hashing Selected ===\n";
        cuckoo_table = new HashTableCuckoo();
    } else {
        cout << "Invalid choice.\n";
        return 1;
    }

    string line;
    while (true) {
        print_menu();
        getline(cin, line);
        if (line.empty()) continue;
        
        istringstream iss(line);
        string cmd, key, val;
        iss >> cmd;

        if (cmd == "exit") {
            break;
        } else if (cmd == "analyze") {
            run_empirical_analysis();
        } else if (cmd == "insert") {
            iss >> key >> val;
            if (key.empty() || val.empty()) { 
                cout << "Error: insert requires key and value.\n"; 
                continue; 
            }
            
            if (chain_table) {
                int idx = chain_table->getHash(key);
                if (chain_table->getBucket(idx) != nullptr) {
                    cout << "[Chaining] Hash of '" << key << "' = " << idx << ".\n";
                    cout << "  COLLISION! Bucket " << idx << " is occupied. Adding to linked list.\n";
                } else {
                    cout << "[Chaining] Hash of '" << key << "' = " << idx << ". Bucket is empty. Inserting.\n";
                }
                chain_table->insert(key, val);
            }
            
            if (cuckoo_table) {
                cout << "[Cuckoo] Inserting '" << key << "':\n";
                string log;
                cuckoo_table->insert(key, val, log);
                cout << log;
            }

        } else if (cmd == "get") {
            iss >> key;
            if (key.empty()) { 
                cout << "Error: get requires key.\n"; 
                continue; 
            }
            
            if (chain_table) {
                demo_bloom_filter(key, chain_table->getBloomBits(), chain_table->getBloomHash(key));
                if (chain_table->bloomCheck(key)) {
                    cout << "[Chaining] Searching bucket " << chain_table->getHash(key) << "...\n";
                    cout << "Result: " << chain_table->get(key) << "\n";
                } else {
                    cout << "Result: NOT_FOUND\n";
                }
            }
            
            if (cuckoo_table) {
                demo_bloom_filter(key, cuckoo_table->getBloomBits(), cuckoo_table->getBloomHash(key));
                if (cuckoo_table->bloomCheck(key)) {
                    int h1 = cuckoo_table->getHash1(key);
                    int h2 = cuckoo_table->getHash2(key);
                    cout << "[Cuckoo] Checking Table 1 at index " << h1 << " and Table 2 at index " << h2 << "...\n";
                    cout << "Result: " << cuckoo_table->get(key) << "\n";
                } else {
                    cout << "Result: NOT_FOUND\n";
                }
            }

        } else if (cmd == "remove") {
            iss >> key;
            if (key.empty()) { 
                cout << "Error: remove requires key.\n"; 
                continue; 
            }
            bool ok = chain_table ? chain_table->remove(key) : cuckoo_table->remove(key);
            cout << (ok ? "Removed successfully.\n" : "Key not found.\n");

        } else if (cmd == "print") {
            if (chain_table) {
                cout << "--- Chaining Table State (Capacity " << chain_table->getCapacity() << ") ---\n";
                bool empty = true;
                for (int i = 0; i < chain_table->getCapacity(); i++) {
                    if (chain_table->getBucket(i) != nullptr) {
                        empty = false;
                        cout << "Bucket[" << i << "]: ";
                        ChainNode* cur = chain_table->getBucket(i);
                        while (cur) {
                            cout << "(" << cur->key << ": " << cur->value << ") -> ";
                            cur = cur->next;
                        }
                        cout << "NULL\n";
                    }
                }
                if (empty) cout << "(Table is empty)\n";
                cout << "--------------------------------------\n";
            }
            if (cuckoo_table) {
                cout << "--- Cuckoo Table State ---\n";
                cout << "Table 1:\n";
                for (int i = 0; i < cuckoo_table->getCap(); i++) {
                    if (cuckoo_table->isOcc1(i)) cout << "  [" << i << "]: " << cuckoo_table->getEntry1(i).key << " -> " << cuckoo_table->getEntry1(i).value << "\n";
                }
                cout << "Table 2:\n";
                for (int i = 0; i < cuckoo_table->getCap(); i++) {
                    if (cuckoo_table->isOcc2(i)) cout << "  [" << i << "]: " << cuckoo_table->getEntry2(i).key << " -> " << cuckoo_table->getEntry2(i).value << "\n";
                }
                cout << "--------------------------\n";
            }
        } else {
            cout << "Unknown command.\n";
        }
    }

    if (chain_table) delete chain_table;
    if (cuckoo_table) delete cuckoo_table;
    
    return 0;
}