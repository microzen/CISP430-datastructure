#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <map>

using namespace std;

class PerfaceHashTable {
public:
    PerfaceHashTable(vector<string> orignal) {
        const string letters[] = {"a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "i", "m", "n", "o", "p", "q",
                                  "r", "s", "t", "u", "v", "w", "x", "y", "z"};
        unsigned int count;
        g = new vector<int>();

        vector<string> record;

        do {
            count = 0;
            min = 28;
            const int SIZE = 26;

            g->clear();
            qu.clear();
            map.clear();
            p = vector<unsigned long long>(26);
            isInsert = vector<bool>(orignal.size(), false);
            table = vector<string>(orignal.size());
            relatingTable = vector<vector<string>>(26);
//            long long _prime[] = {703647353,8533829,1693773553,208779803,2121252631,1516894979,1675034321,938452421,1449902593,1015467461,908822219,1671236429,1532009527,154335619,1905700891,1543662863,591362087,467689697,669765973,1793956303,352878133,1620129443,1570304159,1675361503,2142433001,1013104973};
            long long _prime[] = {864244637, 1927575011, 1961235247, 753491807, 225448177, 946256693, 1619766013,
                                  1904250947, 796824617, 522474881, 174625159, 1462335097, 1663001381, 564225481,
                                  1796483699, 2028919157, 150701479, 956520953, 184739501, 1802721727, 1644454561,
                                  231908491, 2836003, 419759693, 416842033, 772375321};
            for (int i = 0; i < 26; ++i) {
                p[i] = _prime[i];
//                p[i] = nextPrime(rand() % INT32_MAX);
            }


            for (int i = 0; i < 26; ++i) {
                g->push_back(i);
            }
            for (auto item: orignal) {
                string word = item;
                for (int i = item.size(); i < SIZE; ++i) {
                    word = word +
                           letters[(getIndex(word[0]) + getIndex(word[1]) + getIndex(word[word.size() - 2]) +
                                    getIndex(word[word.size() - 1]) + p[i]) %
                                   26];
                }
                map.insert(pair<string, bool>(word, true));
                qu.push_back(word);
            }
            vector<int> test(26, 0);
            bool con = false;
            for (auto item: qu) {
                int i1 = getFristKey(item);
                int i2 = getSecondKey(item);
                test[i1] = test[i1] + 1;
                test[i2] = test[i2] + 1;
                if (test[i1] > 3 || test[i2] > 3) {
                    con = true;
                    break;
                }
            }
            if (con) continue;

            cout << "long long _prime[] = {";
            for (int i = 0; i < SIZE; i++) {
                cout << "," << p[i];
            }
            cout << "};" << endl;

            while (!qu.empty()) {

                if (min > qu.size()) {
                    min = qu.size();
                    record.clear();
                    for (auto item: qu) {
                        record.push_back(item);
                    }
                }

                count++;
                if (count == 3500000) {
                    cout << "Min Size: " << min << endl;
                    break;
                }

                int ran = rand() % 2;
                if (ran == 0) {
                    string key = qu.front();
                    if (!this->insert(key)) continue;
                    qu.pop_front();;
                } else {
                    string key = qu.back();
                    if (!this->insert(key)) continue;
                    qu.pop_back();;
                }
            }
            for (int i = 0; i < record.size(); ++i) {
                if (record[i] != "") {
                    cout << "index: " << i << "\tkey: " << record[i] << "\t\thashing:" << hashing(record[i]) << endl;
                } else {
                    cout << "index: " << i << "\tkey: " << record[i] << endl;
                }
            }
        } while (!qu.empty());

        cout << "DONE!!!";
        for (int i = 0; i < table.size(); ++i) {
            cout << "index: " << i << "\tkey: " << table[i] << "\t\thashing:" << hashing(table[i]) << endl;
        }
        cout << "int g[] = {";
        for (auto item: *g) {
            cout << "," << item;
        }
        cout << "}" << endl;

    }

    vector<string> create(vector<string> keys) {
        vector<string> result(keys.size(), "");
        for (int i = 0; i < keys.size(); ++i) {
            int index = hashing(keys[i]);
            result[index] = keys[i];
        }
        return result;
    }

private:
    vector<vector<string>> relatingTable;
    vector<string> table;
    vector<bool> isInsert;
    map<string, bool> map;
    deque<string> qu;
    vector<int> *g;
    vector<unsigned long long> p;
    int min;

    bool insert(string key) {
        int index = hashing(key);
        if (isInsert[index]) {
            if (table[index] != key) {
                int re = rand() % 28;
                int letterIndex;

                switch (re % 2) {
                    case 0:
                        letterIndex = getFristKey(key);
                        break;
                    case 1:
                        letterIndex = getSecondKey(key);
                        break;
//                    case 2:
//                        letterIndex = getThirdKey(key);
//                        break;
//                    case 3:
//                        letterIndex = getFourthKey(key);
//                        break;
                    default:
                        letterIndex = getIndex(key[re % key.size()]);
                        break;
                }

                for (int i = 0; i < relatingTable[letterIndex].size(); i++) {
                    string word = relatingTable[letterIndex][i];
                    if (!map.at(word)) {
                        qu.push_front(word);
                        int hashingIndex = hashing(word);
                        isInsert[hashingIndex] = false;
                        table[hashingIndex] = "";
                        map.at(word) = true;
                    }
                }
                relatingTable[letterIndex].clear();
                (*g)[letterIndex] = re;
                return false;
            }
        } else {
            table[index] = key;
            isInsert[index] = true;
            map.at(key) = false;
            insertToRelatingTable(key);
        }
        return true;
    }

    void insertToRelatingTable(string key) {
        relatingTable[getFristKey(key)].push_back(key);
        relatingTable[getSecondKey(key)].push_back(key);
//        relatingTable[getThirdKey(key)].push_back(key);
//        relatingTable[getFourthKey(key)].push_back(key);

    }

    int hashing(string key) {
        int n1, n2, n3, n4;

        n1 = getFristKey(key);
        n2 = getSecondKey(key);
//        n3 = getThirdKey(key);
//        n4 = getFourthKey(key);

        int index = (
                            (*g)[n1]
                            + (*g)[n2]
//                            + (*g)[n3]
//                            + (*g)[n4]
//                +(*g)[getThirdKey(key)]
//                +(*g)[getFourthKey(key)]
                    ) % table.size();
        return index;
    }

    int getFristKey(string key) {
//        if (key.size() == 2) return getIndex(key[0]);
//        if (key.size() == 3) return getIndex(key[0]);
//        if (key.size() == 4) return getIndex(key[0]);
        return getIndex(key[p[0] % key.size()]);
    }

    int getSecondKey(string key) {
//        if (key.size() == 2) return getIndex(key[1]);
//        if (key.size() == 3) return getIndex(key[1]);
//        if (key.size() == 4) return getIndex(key[1]);
        return getIndex(key[p[1] % key.size()]);
    }

    int getThirdKey(string key) {
//        if (key.size() == 2) return getIndex(key[p[2] % key.size()]);
//        if (key.size() == 3) return getIndex(key[2]);
//        if (key.size() == 4) return getIndex(key[2]);
        return getIndex(key[p[2] % key.size()]);
    }

    int getFourthKey(string key) {
        if (key.size() == 2) return getIndex(key[p[2] % key.size()]);
        if (key.size() == 3) return getIndex(key[p[2] % key.size()]);
        if (key.size() == 4) return getIndex(key[3]);
        return getIndex(key[p[2] % key.size()]);
    }

    int getIndex(char ch) {
        return (ch - 97);
    }

    unsigned long long nextPrime(unsigned long long next) {

        unsigned long long number = (next + 1);
        while (!isPrime(number)) {
            number++;
        }
        return number;
    }

    bool isPrime(unsigned long long n) {

        if (n == 1) return false;
        else if (n == 2) return true;
        else if (n % 2 == 0) return false;

        for (long i = 3; i <= sqrt(n); i += 2) {
            if (n % i == 0) return false;
        }
        return true;
    }
};

class PerfectHashingGenerator {
public:
    PerfectHashingGenerator() {
        g = {13, 1, 5, 2, 20, 24, 27, 7, 1, 17, 25, 11, 17, 24, 9, 12, 27, 5, 0, 24, 6, 21, 12, 0, 6, 1};
        primes = {864244637, 1927575011, 1961235247, 753491807, 225448177, 946256693, 1619766013, 1904250947, 796824617,
                  522474881, 174625159, 1462335097, 1663001381, 564225481, 1796483699, 2028919157, 150701479, 956520953,
                  184739501, 1802721727, 1644454561, 231908491, 2836003, 419759693, 416842033, 772375321};
    }
    int hashing(string key){
        const string letters[] = {"a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "i", "m", "n", "o", "p", "q",
                                  "r", "s", "t", "u", "v", "w", "x", "y", "z"};
        for(int i = key.size(); i< primes.size(); i++){
            key = key +
                   letters[(getIndex(key[0]) + getIndex(key[1]) + getIndex(key[key.size() - 2]) +
                            getIndex(key[key.size() - 1]) + primes[i]) %
                           26];
        }
        int n1 = getIndex(key[primes[0] % key.size()]);
        int n2 = getIndex(key[primes[1] % key.size()]);
        int index = (g[n1] + g[n2]) % 28;
        return index;
    }

private:
    vector<int> g;
    vector<long> primes;
    int getIndex(char ch) {
        return (ch - 97);
    }
};

int main() {
    srand(time(NULL));
    string uniqueKeywords[] = {
            "auto", "break", "case",
            "char", "class", "const",
            "continue", "do", "double",
            "float", "for", "friend",
            "int", "long", "new",
            "operator", "private", "public",
            "short", "signed", "static",
            "struct", "switch", "union",
            "unsigned", "virtual", "void",
            "while",
    };
    const int SIZE = 28;
//    vector<string> o;
    PerfectHashingGenerator generator;
    for (int i = 0; i < SIZE; ++i) {
        cout << uniqueKeywords[i] << ": " << generator.hashing( uniqueKeywords[i]) << endl;
    }
//    PerfaceHashTable p(o);
//    auto result = p.create(o);
//
//    for(int i = 0;i < result.size(); i++){
////        cout << "index: " << i << "\t key: " << result[i] << endl;
//    }

}