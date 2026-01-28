#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <cmath>

using namespace std;

struct MapCell {
    char symbol;
    int x, y;
    bool explored;
    MapCell* right;
    MapCell* left;
    MapCell* down;
    MapCell* up;
    
    MapCell(char sym, int xPos, int yPos) 
        : symbol(sym), x(xPos), y(yPos), explored(false), 
          right(nullptr), left(nullptr), down(nullptr), up(nullptr) {}
};

class MapRow {
private:
    MapCell* head;
    MapCell* tail;
    int y;
    
public:
    MapRow(int rowY) : head(nullptr), tail(nullptr), y(rowY) {}
    
    void addCell(char symbol, int x) {
        MapCell* newCell = new MapCell(symbol, x, y);
        if (!head) {
            head = tail = newCell;
        } else {
            tail->right = newCell;
            newCell->left = tail;
            tail = newCell;
        }
    }
    
    MapCell* getCellAt(int x) {
        MapCell* current = head;
        while (current && current->x != x) {
            current = current->right;
        }
        return current;
    }
    
    MapCell* getHead() { return head; }
    
    int getY() const { return y; }
    
    ~MapRow() {
        MapCell* current = head;
        while (current) {
            MapCell* next = current->right;
            delete current;
            current = next;
        }
    }
};

class DungeonMap {
private:
    MapRow** rows;
    int width, height;
    
    void connectRowsVertically() {
        for (int y = 0; y < height - 1; y++) {
            MapRow* currentRow = rows[y];
            MapRow* nextRow = rows[y + 1];
            
            if (!currentRow || !nextRow) continue;
            
            MapCell* cellCurrent = currentRow->getHead();
            MapCell* cellNext = nextRow->getHead();
            
            while (cellCurrent && cellNext) {
                if (cellCurrent->x == cellNext->x) {
                    cellCurrent->down = cellNext;
                    cellNext->up = cellCurrent;
                }
                cellCurrent = cellCurrent->right;
                cellNext = cellNext->right;
            }
        }
    }
    
public:
    DungeonMap(int w, int h) : width(w), height(h) {
        rows = new MapRow*[height];
        for (int i = 0; i < height; i++) {
            rows[i] = nullptr;
        }
        generateDungeon();
        connectRowsVertically();
    }
    
    void generateDungeon() {
        srand(time(nullptr));
        
        for (int y = 0; y < height; y++) {
            MapRow* newRow = new MapRow(y);
            rows[y] = newRow;
            
            for (int x = 0; x < width; x++) {
                char symbol = '.';
                
                if (x > 3 && x < width-4 && y > 3 && y < height-4) {
                    if (rand() % 100 < 10) symbol = 'D';
                    if (rand() % 100 < 5) symbol = 'C';
                    if (rand() % 100 < 8) symbol = 'E';
                }
                
                newRow->addCell(symbol, x);
            }
        }
        
        MapCell* startCell = getCell(1, 1);
        if (startCell) {
            startCell->symbol = '.';
        }
    }
    
    MapRow* getRowByY(int y) {
        if (y >= 0 && y < height) {
            return rows[y];
        }
        return nullptr;
    }
    
    MapRow* getNextRow(MapRow* row) {
        if (!row) return nullptr;
        int nextY = row->getY() + 1;
        if (nextY < height) {
            return rows[nextY];
        }
        return nullptr;
    }
    
    MapCell* getCell(int x, int y) {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            return nullptr;
        }
        MapRow* row = getRowByY(y);
        if (!row) return nullptr;
        return row->getCellAt(x);
    }
    
    bool isWalkable(int x, int y) {
        MapCell* cell = getCell(x, y);
        return cell && (cell->symbol == '.' || cell->symbol == 'D' || 
                       cell->symbol == 'C' || cell->symbol == 'E');
    }
    
    void exploreArea(int centerX, int centerY, int radius) {
        for (int dy = -radius; dy <= radius; dy++) {
            int yPos = centerY + dy;
            if (yPos < 0 || yPos >= height) continue;
            
            MapRow* row = rows[yPos];
            if (!row) continue;
            
            MapCell* centerCell = row->getCellAt(centerX);
            if (!centerCell) continue;
            
            MapCell* current = centerCell;
            
            centerCell->explored = true;
            
            current = centerCell->left;
            for (int i = 1; i <= radius && current; i++) {
                current->explored = true;
                current = current->left;
            }
            
            current = centerCell->right;
            for (int i = 1; i <= radius && current; i++) {
                current->explored = true;
                current = current->right;
            }
        }
    }
    
    void display(int playerX, int playerY) {
        cout << "\n";
        for (int y = 0; y < height; y++) {
            MapRow* row = rows[y];
            if (!row) continue;
            
            MapCell* currentCell = row->getHead();
            
            while (currentCell) {
                if (currentCell->x == playerX && currentCell->y == playerY) {
                    cout << '@';
                } else if (!currentCell->explored) {
                    cout << ' ';
                } else {
                    cout << currentCell->symbol;
                }
                
                currentCell = currentCell->right;
            }
            cout << "\n";
        }
        cout << "\n";
    }
    
    ~DungeonMap() {
        for (int i = 0; i < height; i++) {
            delete rows[i];
        }
        delete[] rows;
    }
};

struct InventoryItem {
    string name;
    string type;
    int value;
    InventoryItem* next;
    InventoryItem* prev;
    
    InventoryItem(string n, string t, int v) 
        : name(n), type(t), value(v), next(nullptr), prev(nullptr) {}
};

class Inventory {
private:
    InventoryItem* head;
    InventoryItem* tail;
    int capacity;
    int count;
    
public:
    Inventory(int cap = 10) : head(nullptr), tail(nullptr), capacity(cap), count(0) {}
    
    bool addItem(string name, string type, int value) {
        if (count >= capacity) {
            cout << "Inventory full!\n";
            return false;
        }
        
        InventoryItem* newItem = new InventoryItem(name, type, value);
        
        if (!head) {
            head = tail = newItem;
        } else {
            tail->next = newItem;
            newItem->prev = tail;
            tail = newItem;
        }
        count++;
        return true;
    }
    
    InventoryItem* findItem(string name) {
        InventoryItem* current = head;
        while (current) {
            if (current->name == name) return current;
            current = current->next;
        }
        return nullptr;
    }
    
    bool removeItem(string name) {
        InventoryItem* item = findItem(name);
        if (!item) return false;
        
        if (item->prev) item->prev->next = item->next;
        if (item->next) item->next->prev = item->prev;
        
        if (item == head) head = item->next;
        if (item == tail) tail = item->prev;
        
        delete item;
        count--;
        return true;
    }
    
    void display() {
        cout << "=== INVENTORY (" << count << "/" << capacity << ") ===\n";
        InventoryItem* current = head;
        int index = 1;
        
        while (current) {
            cout << index << ". " << current->name 
                 << " [" << current->type << "] Value: " << current->value << "\n";
            current = current->next;
            index++;
        }
        
        if (count == 0) {
            cout << "(Empty)\n";
        }
    }
    
    ~Inventory() {
        InventoryItem* current = head;
        while (current) {
            InventoryItem* next = current->next;
            delete current;
            current = next;
        }
    }
};

struct Enemy {
    string name;
    int x, y;
    int health;
    int attack;
    bool alive;
    Enemy* next;
    
    Enemy(string n, int posX, int posY, int hp, int atk)
        : name(n), x(posX), y(posY), health(hp), attack(atk), alive(true), next(nullptr) {}
    
    void takeDamage(int damage) {
        health -= damage;
        if (health <= 0) {
            health = 0;
            alive = false;
        }
    }
};

class EnemyList {
private:
    Enemy* head;
    
public:
    EnemyList() : head(nullptr) {}
    
    void addEnemy(string name, int x, int y, int hp, int atk) {
        Enemy* newEnemy = new Enemy(name, x, y, hp, atk);
        newEnemy->next = head;
        head = newEnemy;
    }
    
    Enemy* findEnemyAt(int x, int y) {
        Enemy* current = head;
        while (current) {
            if (current->x == x && current->y == y && current->alive) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }
    
    void removeDeadEnemies() {
        Enemy* current = head;
        Enemy* prev = nullptr;
        
        while (current) {
            if (!current->alive) {
                cout << current->name << " defeated!\n";
                
                if (prev) {
                    prev->next = current->next;
                } else {
                    head = current->next;
                }
                
                Enemy* toDelete = current;
                current = current->next;
                delete toDelete;
            } else {
                prev = current;
                current = current->next;
            }
        }
    }
    
    void moveEnemiesTowards(int targetX, int targetY, DungeonMap& map) {
        Enemy* current = head;
        
        while (current) {
            if (current->alive) {
                int dx = targetX - current->x;
                int dy = targetY - current->y;
                
                int newX = current->x;
                int newY = current->y;
                
                if (abs(dx) > 0) {
                    newX += (dx > 0) ? 1 : -1;
                } else if (abs(dy) > 0) {
                    newY += (dy > 0) ? 1 : -1;
                }
                
                current->x = newX;
                current->y = newY;
            }
            current = current->next;
        }
    }
    
    void display() {
        Enemy* current = head;
        cout << "=== ENEMIES IN DUNGEON ===\n";
        
        while (current) {
            if (current->alive) {
                cout << current->name << " at (" << current->x << "," << current->y 
                     << ") HP: " << current->health << "\n";
            }
            current = current->next;
        }
    }
    
    Enemy* getHead() { return head; }
    
    ~EnemyList() {
        Enemy* current = head;
        while (current) {
            Enemy* next = current->next;
            delete current;
            current = next;
        }
    }
};

class Player {
private:
    int x, y;
    int health;
    int maxHealth;
    int attack;
    int defense;
    int level;
    int experience;
    Inventory inventory;
    
public:
    Player(int startX, int startY) 
        : x(startX), y(startY), health(100), maxHealth(100), 
          attack(10), defense(5), level(1), experience(0), inventory(5) {
        
        inventory.addItem("Rusty Sword", "weapon", 5);
        inventory.addItem("Health Potion", "potion", 20);
    }
    
    void move(int dx, int dy, DungeonMap& map) {
        int newX = x + dx;
        int newY = y + dy;
        
        if (newX >= 0 && newX < 20 && newY >= 0 && newY < 15) {
            x = newX;
            y = newY;
            map.exploreArea(x, y, 3);
            cout << "Moved to (" << x << "," << y << ")\n";
        } else {
            cout << "Cannot move there! Out of bounds.\n";
        }
    }
    
    void attackEnemy(Enemy* enemy) {
        if (!enemy) return;
        
        int damage = attack + rand() % 6;
        enemy->takeDamage(damage);
        
        cout << "You hit " << enemy->name << " for " << damage << " damage!\n";
        
        if (!enemy->alive) {
            gainExperience(50);
            cout << enemy->name << " defeated! Gained 50 XP.\n";
        }
    }
    
    void takeDamage(int damage) {
        int actualDamage = max(1, damage - defense);
        health -= actualDamage;
        cout << "You take " << actualDamage << " damage! HP: " << health << "/" << maxHealth << "\n";
        
        if (health <= 0) {
            cout << "You have died!\n";
        }
    }
    
    void gainExperience(int xp) {
        experience += xp;
        cout << "Gained " << xp << " XP. Total: " << experience << "/" << (level * 100) << "\n";
        
        if (experience >= level * 100) {
            levelUp();
        }
    }
    
    void levelUp() {
        level++;
        maxHealth += 20;
        health = maxHealth;
        attack += 5;
        defense += 2;
        
        cout << "\n=== LEVEL UP! ===\n";
        cout << "Reached level " << level << "!\n";
        cout << "HP: " << maxHealth << " Attack: " << attack << " Defense: " << defense << "\n";
        
        experience = 0;
    }
    
    void usePotion() {
        InventoryItem* potion = inventory.findItem("Health Potion");
        if (potion) {
            health = min(maxHealth, health + potion->value);
            inventory.removeItem("Health Potion");
            cout << "Used Health Potion! HP: " << health << "/" << maxHealth << "\n";
        } else {
            cout << "No potions in inventory!\n";
        }
    }
    
    void displayStatus() {
        cout << "\n=== PLAYER STATUS ===\n";
        cout << "Position: (" << x << "," << y << ")\n";
        cout << "HP: " << health << "/" << maxHealth << "\n";
        cout << "Level: " << level << " XP: " << experience << "/" << (level * 100) << "\n";
        cout << "Attack: " << attack << " Defense: " << defense << "\n";
    }
    
    int getX() const { return x; }
    int getY() const { return y; }
    int getHealth() const { return health; }
    bool isAlive() const { return health > 0; }
    Inventory& getInventory() { return inventory; }
    
    void setPosition(int newX, int newY) {
        x = newX;
        y = newY;
    }
};

class DungeonCrawler {
private:
    DungeonMap* map;
    Player* player;
    EnemyList* enemies;
    bool gameRunning;
    
public:
    DungeonCrawler() : gameRunning(true) {
        srand(time(nullptr));
        
        map = new DungeonMap(20, 15);
        player = new Player(1, 1);
        enemies = new EnemyList();
        
        enemies->addEnemy("Goblin", 5, 5, 30, 5);
        enemies->addEnemy("Orc", 8, 8, 50, 8);
        enemies->addEnemy("Skeleton", 12, 3, 25, 6);
        enemies->addEnemy("Spider", 15, 10, 20, 4);
        enemies->addEnemy("Dragon", 18, 12, 100, 15);
        
        map->exploreArea(player->getX(), player->getY(), 3);
    }
    
    void gameLoop() {
        cout << "=== DUNGEON CRAWLER ===\n";
        cout << "Commands: w/a/s/d=move, i=inventory, p=potion, q=quit\n";
        cout << "          m=map, e=enemies, x=attack nearest\n";
        
        while (gameRunning && player->isAlive()) {
            map->display(player->getX(), player->getY());
            player->displayStatus();
            
            Enemy* enemyHere = enemies->findEnemyAt(player->getX(), player->getY());
            if (enemyHere) {
                cout << "You encounter a " << enemyHere->name << "!\n";
                
                player->takeDamage(enemyHere->attack);
                player->attackEnemy(enemyHere);
                enemies->removeDeadEnemies();
                
                cout << "Press Enter to continue...\n";
                cin.ignore();
                cin.get();
                continue;
            }
            
            cout << "\nCommand: ";
            char command;
            cin >> command;
            
            switch (command) {
                case 'w': player->move(0, -1, *map); break;
                case 's': player->move(0, 1, *map); break;
                case 'a': player->move(-1, 0, *map); break;
                case 'd': player->move(1, 0, *map); break;
                    
                case 'i': 
                    player->getInventory().display();
                    cout << "Press Enter to continue...\n";
                    cin.ignore();
                    cin.get();
                    break;
                    
                case 'p':
                    player->usePotion();
                    cout << "Press Enter to continue...\n";
                    cin.ignore();
                    cin.get();
                    break;
                    
                case 'm':
                    cout << "=== FULL MAP ===\n";
                    map->display(player->getX(), player->getY());
                    cout << "Press Enter to continue...\n";
                    cin.ignore();
                    cin.get();
                    break;
                    
                case 'e':
                    enemies->display();
                    cout << "Press Enter to continue...\n";
                    cin.ignore();
                    cin.get();
                    break;
                    
                case 'x':
                    attackNearestEnemy();
                    break;
                    
                case 'q':
                    gameRunning = false;
                    cout << "Thanks for playing!\n";
                    break;
                    
                default:
                    cout << "Unknown command.\n";
            }
            
            enemies->moveEnemiesTowards(player->getX(), player->getY(), *map);
            
            enemyHere = enemies->findEnemyAt(player->getX(), player->getY());
            if (enemyHere) {
                cout << enemyHere->name << " attacks you!\n";
                player->takeDamage(enemyHere->attack);
            }
            
            enemies->removeDeadEnemies();
            
            if (!player->isAlive()) {
                cout << "\n=== GAME OVER ===\n";
                gameRunning = false;
            }
        }
    }
    
    void attackNearestEnemy() {
        Enemy* nearest = nullptr;
        int nearestDist = 1000;
        
        Enemy* current = enemies->getHead();
        while (current) {
            if (current->alive) {
                int dist = abs(current->x - player->getX()) + abs(current->y - player->getY());
                if (dist < nearestDist && dist <= 2) {
                    nearestDist = dist;
                    nearest = current;
                }
            }
            current = current->next;
        }
        
        if (nearest) {
            cout << "You attack " << nearest->name << " from a distance!\n";
            player->attackEnemy(nearest);
            enemies->removeDeadEnemies();
        } else {
            cout << "No enemies in range!\n";
        }
        
        cout << "Press Enter to continue...\n";
        cin.ignore();
        cin.get();
    }
    
    ~DungeonCrawler() {
        delete map;
        delete player;
        delete enemies;
    }
};

int main() {
    DungeonCrawler game;
    game.gameLoop();
    return 0;
}