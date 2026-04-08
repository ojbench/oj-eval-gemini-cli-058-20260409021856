#ifndef SRC_HPP
#define SRC_HPP

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <fstream>
#include <sstream>
#include <cstring>
#include <algorithm>

class BasicException {
protected:
    std::string msg;
public:
    explicit BasicException(const char *_message) : msg(_message) {}
    virtual const char *what() const {
        return msg.c_str();
    }
};

class ArgumentException: public BasicException {
public:
    explicit ArgumentException(const char *_message) : BasicException(_message) {}
};

class IteratorException: public BasicException {
public:
    explicit IteratorException(const char *_message) : BasicException(_message) {}
};

struct Pokemon {
    char name[12];
    int id;
    std::vector<std::string> types;
};

class Pokedex {
private:
    std::string fileName;
    std::map<int, Pokemon> pokes;
    std::set<std::string> name_set;

    bool isValidName(const std::string& name) const {
        if (name.empty()) return false;
        for (char c : name) {
            if (!isalpha(c)) return false;
        }
        return true;
    }

    bool isValidId(int id) const {
        return id > 0;
    }

    bool isValidType(const std::string& type) const {
        static const std::set<std::string> validTypes = {
            "normal", "fire", "water", "grass", "electric", "ground", "flying"
        };
        return validTypes.count(type) > 0;
    }

    std::vector<std::string> split(const std::string& s, char delimiter) const {
        std::vector<std::string> tokens;
        std::string token;
        std::istringstream tokenStream(s);
        while (std::getline(tokenStream, token, delimiter)) {
            tokens.push_back(token);
        }
        return tokens;
    }

    float getMultiplier(const std::string& attacker, const std::string& defender) const {
        if (attacker == "fire") {
            if (defender == "grass") return 2.0f;
            if (defender == "fire" || defender == "water") return 0.5f;
        } else if (attacker == "water") {
            if (defender == "fire" || defender == "ground") return 2.0f;
            if (defender == "water" || defender == "grass") return 0.5f;
        } else if (attacker == "grass") {
            if (defender == "water" || defender == "ground") return 2.0f;
            if (defender == "fire" || defender == "grass" || defender == "flying") return 0.5f;
        } else if (attacker == "electric") {
            if (defender == "water" || defender == "flying") return 2.0f;
            if (defender == "electric" || defender == "grass") return 0.5f;
            if (defender == "ground") return 0.0f;
        } else if (attacker == "ground") {
            if (defender == "fire" || defender == "electric") return 2.0f;
            if (defender == "grass") return 0.5f;
            if (defender == "flying") return 0.0f;
        } else if (attacker == "flying") {
            if (defender == "grass") return 2.0f;
            if (defender == "electric") return 0.5f;
        }
        return 1.0f;
    }

public:
    explicit Pokedex(const char *_fileName) : fileName(_fileName) {
        std::ifstream fin(fileName);
        if (fin) {
            int count;
            if (fin >> count) {
                for (int i = 0; i < count; ++i) {
                    std::string name, types;
                    int id;
                    fin >> name >> id >> types;
                    Pokemon p;
                    strcpy(p.name, name.c_str());
                    p.id = id;
                    p.types = split(types, '#');
                    pokes[id] = p;
                    name_set.insert(name);
                }
            }
        }
    }

    ~Pokedex() {
        std::ofstream fout(fileName);
        fout << pokes.size() << "\n";
        for (const auto& pair : pokes) {
            fout << pair.second.name << " " << pair.second.id << " ";
            for (size_t i = 0; i < pair.second.types.size(); ++i) {
                fout << pair.second.types[i];
                if (i + 1 < pair.second.types.size()) fout << "#";
            }
            fout << "\n";
        }
    }

    bool pokeAdd(const char *name, int id, const char *types) {
        std::string s_name(name);
        if (!isValidName(s_name)) {
            throw ArgumentException(("Argument Error: PM Name Invalid (" + s_name + ")").c_str());
        }
        if (!isValidId(id)) {
            throw ArgumentException(("Argument Error: PM ID Invalid (" + std::to_string(id) + ")").c_str());
        }
        std::vector<std::string> typeList = split(types, '#');
        for (const auto& t : typeList) {
            if (!isValidType(t)) {
                throw ArgumentException(("Argument Error: PM Type Invalid (" + t + ")").c_str());
            }
        }
        
        if (pokes.count(id) > 0) return false;
        if (name_set.count(s_name) > 0) return false;
        
        Pokemon p;
        strcpy(p.name, name);
        p.id = id;
        p.types = typeList;
        pokes[id] = p;
        name_set.insert(s_name);
        return true;
    }

    bool pokeDel(int id) {
        if (!isValidId(id)) {
            throw ArgumentException(("Argument Error: PM ID Invalid (" + std::to_string(id) + ")").c_str());
        }
        auto it = pokes.find(id);
        if (it == pokes.end()) return false;
        name_set.erase(it->second.name);
        pokes.erase(it);
        return true;
    }

    std::string pokeFind(int id) const {
        if (!isValidId(id)) {
            throw ArgumentException(("Argument Error: PM ID Invalid (" + std::to_string(id) + ")").c_str());
        }
        auto it = pokes.find(id);
        if (it == pokes.end()) return "None";
        return it->second.name;
    }

    std::string typeFind(const char *types) const {
        std::vector<std::string> typeList = split(types, '#');
        for (const auto& t : typeList) {
            if (!isValidType(t)) {
                throw ArgumentException(("Argument Error: PM Type Invalid (" + t + ")").c_str());
            }
        }
        
        std::vector<std::string> result_names;
        for (const auto& pair : pokes) {
            bool has_all = true;
            for (const auto& t : typeList) {
                if (std::find(pair.second.types.begin(), pair.second.types.end(), t) == pair.second.types.end()) {
                    has_all = false;
                    break;
                }
            }
            if (has_all) {
                result_names.push_back(pair.second.name);
            }
        }
        
        if (result_names.empty()) return "None";
        
        std::string res = std::to_string(result_names.size()) + "\n";
        for (size_t i = 0; i < result_names.size(); ++i) {
            res += result_names[i];
            if (i + 1 < result_names.size()) res += "\n";
        }
        return res;
    }

    float attack(const char *type, int id) const {
        std::string s_type(type);
        if (!isValidType(s_type)) {
            throw ArgumentException(("Argument Error: PM Type Invalid (" + s_type + ")").c_str());
        }
        if (!isValidId(id)) {
            throw ArgumentException(("Argument Error: PM ID Invalid (" + std::to_string(id) + ")").c_str());
        }
        auto it = pokes.find(id);
        if (it == pokes.end()) return -1.0f;
        
        float mult = 1.0f;
        for (const auto& def_type : it->second.types) {
            mult *= getMultiplier(s_type, def_type);
        }
        return mult;
    }

    int catchTry() const {
        if (pokes.empty()) return 0;
        
        std::set<int> owned;
        std::set<std::string> available_types;
        
        auto first_it = pokes.begin();
        owned.insert(first_it->first);
        for (const auto& t : first_it->second.types) {
            available_types.insert(t);
        }
        
        bool changed = true;
        while (changed) {
            changed = false;
            for (const auto& pair : pokes) {
                if (owned.count(pair.first) > 0) continue;
                
                bool can_catch = false;
                for (const auto& atk_type : available_types) {
                    float mult = 1.0f;
                    for (const auto& def_type : pair.second.types) {
                        mult *= getMultiplier(atk_type, def_type);
                    }
                    if (mult >= 2.0f) {
                        can_catch = true;
                        break;
                    }
                }
                
                if (can_catch) {
                    owned.insert(pair.first);
                    for (const auto& t : pair.second.types) {
                        available_types.insert(t);
                    }
                    changed = true;
                }
            }
        }
        
        return owned.size();
    }

    struct iterator {
        std::map<int, Pokemon>::iterator it;
        std::map<int, Pokemon>* pokes_ptr;
        bool is_end;

        iterator() : pokes_ptr(nullptr), is_end(true) {}
        iterator(std::map<int, Pokemon>::iterator _it, std::map<int, Pokemon>* _ptr, bool _is_end) 
            : it(_it), pokes_ptr(_ptr), is_end(_is_end) {}

        void check_valid() const {
            if (pokes_ptr == nullptr || is_end) {
                throw IteratorException("Iterator Error: Iterator Invalid");
            }
        }

        iterator &operator++() {
            check_valid();
            ++it;
            if (it == pokes_ptr->end()) is_end = true;
            return *this;
        }
        iterator &operator--() {
            if (pokes_ptr == nullptr) throw IteratorException("Iterator Error: Iterator Invalid");
            if (is_end) {
                if (pokes_ptr->empty()) throw IteratorException("Iterator Error: Iterator Invalid");
                it = pokes_ptr->end();
                --it;
                is_end = false;
            } else {
                if (it == pokes_ptr->begin()) throw IteratorException("Iterator Error: Iterator Invalid");
                --it;
            }
            return *this;
        }
        iterator operator++(int) {
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }
        iterator operator--(int) {
            iterator tmp = *this;
            --(*this);
            return tmp;
        }
        iterator & operator = (const iterator &rhs) {
            it = rhs.it;
            pokes_ptr = rhs.pokes_ptr;
            is_end = rhs.is_end;
            return *this;
        }
        bool operator == (const iterator &rhs) const {
            if (pokes_ptr != rhs.pokes_ptr) return false;
            if (is_end != rhs.is_end) return false;
            if (is_end) return true;
            return it == rhs.it;
        }
        bool operator != (const iterator &rhs) const {
            return !(*this == rhs);
        }
        Pokemon & operator*() const {
            check_valid();
            return it->second;
        }
        Pokemon *operator->() const {
            check_valid();
            return &(it->second);
        }
    };

    iterator begin() {
        if (pokes.empty()) return iterator(pokes.end(), &pokes, true);
        return iterator(pokes.begin(), &pokes, false);
    }

    iterator end() {
        return iterator(pokes.end(), &pokes, true);
    }
};

#endif
