#include <iostream>
#include <string>
#include <cctype>

using namespace std;

struct Node {
    string word;
    Node* next;

    Node(const string& w) : word(w), next(nullptr) {}
};

class HashTable {
private:
    Node** table;        
    int size;            
    int itemCount;       

    // Хэш-функция: сумма ASCII кодов по модулю размера
    int hashFunction(const string& word) const {
        int sum = 0;
        for (char ch : word) {
            sum += static_cast<int>(ch);
        }
        return sum % size;
    }

public:
    HashTable(int tableSize) : size(tableSize), itemCount(0) {
        table = new Node * [size];
        for (int i = 0; i < size; i++) {
            table[i] = nullptr;
        }
    }

    ~HashTable() {
        for (int i = 0; i < size; i++) {
            Node* current = table[i];
            while (current != nullptr) {
                Node* toDelete = current;
                current = current->next;
                delete toDelete;
            }
        }
        delete[] table;
    }

    // Вставка слова в таблицу
    void insert(const string& word) {
        if (search(word, false)) {
            cout << "Слово \"" << word << "\" уже существует в таблице.\n";
            return;
        }

        int index = hashFunction(word);

        Node* newNode = new Node(word);

        newNode->next = table[index];
        table[index] = newNode;

        itemCount++;

        cout << "Слово \"" << word << "\" добавлено в ячейку " << index << ".\n";

        if (newNode->next != nullptr) {
            cout << "    (Возникла коллизия)\n";
        }

        cout << "\n";
    }

    // Поиск слова в таблице
    bool search(const string& word, bool showMessage = true) {
        int index = hashFunction(word);
        int position = -1;

        Node* current = table[index];
        int pos = 0;

        while (current != nullptr) {
            if (current->word == word) {
                if (showMessage) {
                    cout << "\nСлово \"" << word << "\" найдено\n";
                    cout << "Ячейка таблицы: " << index << "\n";
                    cout << "Позиция в списке коллизий: " << pos << "\n";
                }
                return true;
            }
            current = current->next;
            pos++;
        }

        if (showMessage) {
            cout << "\nСлово \"" << word << "\" не найдено.\n";
            cout << "Ожидаемая ячейка: " << index << " (не содержит искомого слова)\n\n";
        }
        return false;
    }

    // Вывод таблицы
    void display() const {
        cout << "\n=== СОДЕРЖИМОЕ ХЭШ-ТАБЛИЦЫ ===\n";
        cout << "Всего слов: " << itemCount << "\n";
        cout << "Размер таблицы: " << size << "\n\n";

        for (int i = 0; i < size; i++) {
            cout << "Ячейка " << i << ": ";
            if (table[i] == nullptr) {
                cout << "пусто";
            }
            else {
                Node* current = table[i];
                bool first = true;
                while (current != nullptr) {
                    if (!first) cout << " -> ";
                    cout << "\"" << current->word << "\"";
                    current = current->next;
                    first = false;
                }
            }
            cout << "\n";
        }
        cout << "\n";
    }

    int getItemCount() const { return itemCount; }

    int getSize() const { return size; }
};

bool isValidWord(const string& word) {
    if (word.empty()) return false;
    for (char ch : word) {
        if (!isalpha(ch)) return false;
    }
    return true;
}

void showMenu() {
    cout << "Меню (выберите пункт вводом числа от 1 до 4)\n";
    cout << "1. Добавить слово\n";
    cout << "2. Поиск слова\n";
    cout << "3. Показать всю таблицу\n";
    cout << "4. Выход\n";
}

int main() {
    setlocale(LC_ALL, "Russian");

    int tableSize;
    cout << "Введите размер хэш-таблицы (не более 26): ";
    cin >> tableSize;

    if (tableSize < 1) tableSize = 1;
    if (tableSize > 26) {
        cout << "Размер ограничен 26. Устанавлен размер = 26.\n";
        tableSize = 26;
    }

    HashTable hashTable(tableSize);

    int choice;
    string word;

    do {
        showMenu();
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Введите слово для добавления: ";
            cin >> word;
            for (char& ch : word) ch = tolower(ch);
            if (isValidWord(word)) {
                hashTable.insert(word);
            }
            else {
                cout << "Ошибка: слово должно содержать только буквы латиницы!\n";
            }
            break;

        case 2:
            cout << "Введите слово для поиска: ";
            cin >> word;
            for (char& ch : word) ch = tolower(ch);
            if (isValidWord(word)) {
                hashTable.search(word);
            }
            else {
                cout << "Ошибка: некорректный ввод!\n";
            }
            break;

        case 3:
            hashTable.display();
            break;

        case 4:
            break;

        default:
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Ошибка! Введите число от 1 до 4.\n";
            break;
        }
    } while (choice != 4);

    return 0;
}