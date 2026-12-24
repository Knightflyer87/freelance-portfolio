# Inventory CLI

A C++17 command-line stock tracker with a local text file. Add items, adjust stock and list inventory, including low-stock warnings. It is a single-user demo, not a production inventory database.

```sh
c++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o inventory
./inventory list
./inventory add NOTEBOOK 12
./inventory adjust NOTEBOOK -3
./inventory list
```

Item IDs support letters, digits, underscores and hyphens; stock must remain nonnegative. The program stores stock in `inventory.txt` in the current directory. Low stock is defined as fewer than five units.
