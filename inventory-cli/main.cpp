#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <stdexcept>
#include <string>

using Inventory = std::map<std::string, long long>;

bool valid_id(const std::string& id) {
    if(id.empty()) return false;
    for(unsigned char c : id) if(!std::isalnum(c) && c != '_' && c != '-') return false;
    return true;
}
long long parse(const std::string& s) {
    std::size_t n = 0;
    long long v = std::stoll(s, &n);
    if(n != s.size()) throw std::invalid_argument("Invalid integer");
    return v;
}
Inventory load() {
    Inventory items;
    std::ifstream in("inventory.txt");
    std::string id; long long quantity;
    while(in >> id) {
        if(!(in >> quantity) || !valid_id(id) || quantity < 0 || items.count(id))
            throw std::runtime_error("Invalid inventory file");
        items[id] = quantity;
    }
    return items;
}
void save(const Inventory& items) {
    std::ofstream out("inventory.txt");
    for(const auto& [id, quantity] : items) out << id << ' ' << quantity << '\n';
    out.close();
    if(!out) throw std::runtime_error("Could not save inventory");
}
int main(int argc, char* argv[]) {
    try {
        if(argc < 2) throw std::invalid_argument("Usage: inventory list | add ID QTY | adjust ID DELTA");
        Inventory items = load();
        std::string cmd = argv[1];
        if(cmd == "list" && argc == 2) {
            for(const auto& [id, quantity] : items)
                std::cout << id << '\t' << quantity << (quantity < 5 ? " (LOW STOCK)" : "") << '\n';
        } else if((cmd == "add" || cmd == "adjust") && argc == 4) {
            std::string id = argv[2]; auto value = parse(argv[3]);
            if(!valid_id(id)) throw std::invalid_argument("Invalid item ID");
            if(cmd == "add") {
                if(items.count(id) || value < 0) throw std::invalid_argument("Existing item or negative stock");
                items[id] = value;
            } else {
                if(!items.count(id)) throw std::invalid_argument("Unknown item");
                auto current = items.at(id);
                if(value < -current || (value > 0 && current > std::numeric_limits<long long>::max() - value))
                    throw std::invalid_argument("Stock would be out of range");
                items[id] = current + value;
            }
            save(items);
            std::cout << id << ": " << items[id] << '\n';
        } else throw std::invalid_argument("Usage: inventory list | add ID QTY | adjust ID DELTA");
        return 0;
    } catch(const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
