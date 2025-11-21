#include <iostream>
#include <vector>
#include <map>
using namespace std;

class CacheSimulator {
    int cacheSize, setSize;
    string type;
    map<int, vector<int>> cache; // set -> blocks
    int hits = 0, misses = 0;

public:
    CacheSimulator(int cacheSize, int setSize, string type)
        : cacheSize(cacheSize), setSize(setSize), type(type) {}

    void accessMemory(vector<int> memoryAccesses) {
        if (type == "Direct") simulateDirect(memoryAccesses);
        else if (type == "Fully") simulateFully(memoryAccesses);
        else if (type == "Set") simulateSet(memoryAccesses);

        cout << "\nCache Type: " << type << " Mapping" << endl;
        cout << "Total Accesses: " << memoryAccesses.size() << endl;
        cout << "Cache Hits: " << hits << endl;
        cout << "Cache Misses: " << misses << endl;
        cout << "Efficiency: " << (hits * 100.0 / (hits + misses)) << "%" << endl;
    }

private:
    void simulateDirect(vector<int> &accesses) {
        map<int, int> directCache; // line -> block
        for (int block : accesses) {
            int line = block % cacheSize;
            if (directCache[line] == block) hits++;
            else {
                misses++;
                directCache[line] = block;
            }
        }
    }

    void simulateFully(vector<int> &accesses) {
        vector<int> cacheBlocks;
        for (int block : accesses) {
            bool found = false;
            for (int b : cacheBlocks)
                if (b == block) { found = true; break; }

            if (found) hits++;
            else {
                misses++;
                if ((int)cacheBlocks.size() >= cacheSize)
                    cacheBlocks.erase(cacheBlocks.begin()); // remove oldest
                cacheBlocks.push_back(block);
            }
        }
    }

    void simulateSet(vector<int> &accesses) {
        int numSets = cacheSize / setSize;
        map<int, vector<int>> sets; // set number -> blocks
        for (int block : accesses) {
            int setNum = block % numSets;
            vector<int> &currSet = sets[setNum];
            bool found = false;
            for (int b : currSet)
                if (b == block) { found = true; break; }

            if (found) hits++;
            else {
                misses++;
                if ((int)currSet.size() >= setSize)
                    currSet.erase(currSet.begin()); // remove oldest
                currSet.push_back(block);
            }
        }
    }
};

int main() {
    vector<int> memoryAccesses = {1, 2, 3, 1, 4, 2, 5, 1, 2, 3, 6};

    int cacheSize = 4; // total cache lines
    int setSize = 2;   // used for set-associative

    CacheSimulator direct(cacheSize, 1, "Direct");
    direct.accessMemory(memoryAccesses);

    CacheSimulator fully(cacheSize, cacheSize, "Fully");
    fully.accessMemory(memoryAccesses);

    CacheSimulator setAssoc(cacheSize, setSize, "Set");
    setAssoc.accessMemory(memoryAccesses);

    return 0;
}
