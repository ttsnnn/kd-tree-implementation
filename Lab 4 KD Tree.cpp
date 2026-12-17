#include <iostream>
#include <cmath>
#include <limits>
#include <Windows.h>
using namespace std;

struct Node {
    double point[2]; 
    Node* left;
    Node* right;

    Node(double x, double y) {
        point[0] = x;
        point[1] = y;
        left = right = nullptr;
    }
};

class KDTree {
private:
    Node* root;

    Node* insertRec(Node* node, double x, double y, unsigned depth) {
        if (node == nullptr)
            return new Node(x, y);

        unsigned cd = depth % 2; 

        if ((cd == 0 && x < node->point[0]) || (cd == 1 && y < node->point[1]))
            node->left = insertRec(node->left, x, y, depth + 1);
        else
            node->right = insertRec(node->right, x, y, depth + 1);

        return node;
    }

    void printRec(Node* node, unsigned depth, unsigned axis) const {
        if (!node) return;

        printRec(node->right, depth + 1, (axis + 1) % 2);

        for (unsigned i = 0; i < depth; ++i)
            cout << "    ";

        cout << "(" << node->point[0] << ", " << node->point[1] << ")"
            << " [глибина " << depth << ", ось: " << (axis == 0 ? "X" : "Y") << "]"
            << endl;

        printRec(node->left, depth + 1, (axis + 1) % 2);
    }

    Node* findMin(Node* node, int d, unsigned depth) {
        if (!node) return nullptr;

        unsigned cd = depth % 2;

        if (cd == d) {
            if (node->left == nullptr)
                return node;
            return findMin(node->left, d, depth + 1);
        }

        Node* leftMin = findMin(node->left, d, depth + 1);
        Node* rightMin = findMin(node->right, d, depth + 1);
        Node* minNode = node;

        if (leftMin && leftMin->point[d] < minNode->point[d])
            minNode = leftMin;
        if (rightMin && rightMin->point[d] < minNode->point[d])
            minNode = rightMin;

        return minNode;
    }

    Node* deleteRec(Node* node, double x, double y, unsigned depth) {
        if (!node) return nullptr;

        unsigned cd = depth % 2;

        if (node->point[0] == x && node->point[1] == y) {
            if (node->right) {
                Node* minNode = findMin(node->right, cd, depth + 1);
                node->point[0] = minNode->point[0];
                node->point[1] = minNode->point[1];
                node->right = deleteRec(node->right, minNode->point[0], minNode->point[1], depth + 1);
            }
            else if (node->left) {
                Node* minNode = findMin(node->left, cd, depth + 1);
                node->point[0] = minNode->point[0];
                node->point[1] = minNode->point[1];
                node->left = deleteRec(node->left, minNode->point[0], minNode->point[1], depth + 1);
            }
            else {
                delete node;
                return nullptr;
            }
            return node;
        }

        if ((cd == 0 && x < node->point[0]) || (cd == 1 && y < node->point[1]))
            node->left = deleteRec(node->left, x, y, depth + 1);
        else
            node->right = deleteRec(node->right, x, y, depth + 1);

        return node;
    }

    double distance(double x1, double y1, double x2, double y2) const {
        return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
    }

    void nearestRec(Node* node, double x, double y, unsigned depth, Node*& best, double& bestDist) const {
        if (!node) return;

        double dist = distance(x, y, node->point[0], node->point[1]);
        if (dist < bestDist) {
            bestDist = dist;
            best = node;
        }

        unsigned cd = depth % 2;
        Node* next = (cd == 0) ? ((x < node->point[0]) ? node->left : node->right)
            : ((y < node->point[1]) ? node->left : node->right);
        Node* other = (next == node->left) ? node->right : node->left;

        nearestRec(next, x, y, depth + 1, best, bestDist);

        if ((cd == 0 && fabs(x - node->point[0]) < bestDist) ||
            (cd == 1 && fabs(y - node->point[1]) < bestDist))
            nearestRec(other, x, y, depth + 1, best, bestDist);
    }

public:
    KDTree() : root(nullptr) {}

    void insert(double x, double y) {
        root = insertRec(root, x, y, 0);
    }

    void remove(double x, double y) {
        root = deleteRec(root, x, y, 0);
    }

    void display() const {
        if (!root)
            cout << "Дерево порожнє!\n";
        else {
            cout << "\n=== Структура KD-дерева ===\n";
            printRec(root, 0, 0);
        }
    }

    void nearest(double x, double y) const {
        Node* best = nullptr;
        double bestDist = numeric_limits<double>::infinity();
        nearestRec(root, x, y, 0, best, bestDist);
        if (best)
            cout << "Найближчий сусід до (" << x << ", " << y << ") = ("
            << best->point[0] << ", " << best->point[1] << "), відстань = " << bestDist << endl;
        else
            cout << "Дерево порожнє!\n";
    }
};

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    KDTree tree;
    int choice;
    do {
        cout << "\n=== МЕНЮ KD-ДЕРЕВА ===\n";
        cout << "1. Додати точку\n";
        cout << "2. Видалити точку\n";
        cout << "3. Вивести дерево\n";
        cout << "4. Знайти найближчого сусіда\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        cin >> choice;

        double x, y;
        switch (choice) {
        case 1:
            cout << "Введіть координати точки (x, y): ";
            cin >> x >> y;
            tree.insert(x, y);
            cout << "Точку додано!\n";
            break;
        case 2:
            cout << "Введіть координати точки для видалення (x, y): ";
            cin >> x >> y;
            tree.remove(x, y);
            cout << "Точку видалено (якщо вона існувала).\n";
            break;
        case 3:
            tree.display();
            break;
        case 4:
            cout << "Введіть координати точки: ";
            cin >> x >> y;
            tree.nearest(x, y);
            break;
        case 0:
            cout << "Вихід із програми.\n";
            break;
        default:
            cout << "Невірний вибір!\n";
        }
    } while (choice != 0);

    return 0;
}
