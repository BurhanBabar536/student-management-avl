 #include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Student {
public:
    int rollNo;
    string name;
    int age;
    string department;
    float cgpa;

    Student() {
        rollNo = 0;
        name = "";
        age = 0;
        department = "";
        cgpa = 0.0;
    }

    Student(int r, string n, int a, string d, float c) {
        rollNo = r;
        name = n;
        age = a;
        department = d;
        cgpa = c;
    }

    void display() {
        cout << "Roll No: " << rollNo << "\nName: " << name
             << "\nAge: " << age << "\nDepartment: " << department
             << "\nCGPA: " << cgpa << "\n-------------------------\n";
    }

    string toFileString() {
        return to_string(rollNo) + "," + name + "," + to_string(age) + "," + department + "," + to_string(cgpa);
    }

    static Student fromFileString(string line) {
        Student s;
        int i = 0, pos = 0;
        string parts[5];

        while ((pos = line.find(',')) != string::npos && i < 4) {
            parts[i++] = line.substr(0, pos);
            line.erase(0, pos + 1);
        }
        parts[i] = line;

        s.rollNo = stoi(parts[0]);
        s.name = parts[1];
        s.age = stoi(parts[2]);
        s.department = parts[3];
        s.cgpa = stof(parts[4]);

        return s;
    }
};

class Node {
public:
    Student data;
    Node* left;
    Node* right;

    Node(Student s) {
        data = s;
        left = right = NULL;
    }
};

class AVL {
private:
    int height(Node* root) {
        if (root == NULL) return 0;
        int lh = height(root->left);
        int rh = height(root->right);
        return (lh > rh ? lh : rh) + 1;
    }

    int getBalance(Node* root) {
        if (root == NULL) return 0;
        return height(root->left) - height(root->right);
    }

    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;
        x->right = y;
        y->left = T2;
        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;
        y->left = x;
        x->right = T2;
        return y;
    }

    Node* minValueNode(Node* root) {
        Node* current = root;
        while (current && current->left != NULL)
            current = current->left;
        return current;
    }

public:
    Node* insert(Node* root, Student s) {
        if (root == NULL) return new Node(s);

        if (s.rollNo < root->data.rollNo)
            root->left = insert(root->left, s);
        else if (s.rollNo > root->data.rollNo)
            root->right = insert(root->right, s);
        else
            return root;

        int balance = getBalance(root);

        if (balance > 1 && s.rollNo < root->left->data.rollNo)
            return rightRotate(root);

        if (balance < -1 && s.rollNo > root->right->data.rollNo)
            return leftRotate(root);

        if (balance > 1 && s.rollNo > root->left->data.rollNo) {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        if (balance < -1 && s.rollNo < root->right->data.rollNo) {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    Node* deleteNode(Node* root, int key) {
        if (root == NULL) return root;

        if (key < root->data.rollNo)
            root->left = deleteNode(root->left, key);
        else if (key > root->data.rollNo)
            root->right = deleteNode(root->right, key);
        else {
            if (root->left == NULL || root->right == NULL) {
                Node* temp = root->left ? root->left : root->right;
                if (temp == NULL) {
                    temp = root;
                    root = NULL;
                } else {
                    *root = *temp;
                }
                delete temp;
            } else {
                Node* temp = minValueNode(root->right);
                root->data = temp->data;
                root->right = deleteNode(root->right, temp->data.rollNo);
            }
        }

        if (root == NULL) return root;

        int balance = getBalance(root);

        if (balance > 1 && getBalance(root->left) >= 0)
            return rightRotate(root);

        if (balance > 1 && getBalance(root->left) < 0) {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        if (balance < -1 && getBalance(root->right) <= 0)
            return leftRotate(root);

        if (balance < -1 && getBalance(root->right) > 0) {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    void inorder(Node* root) {
        if (root) {
            inorder(root->left);
            root->data.display();
            inorder(root->right);
        }
    }

    Node* search(Node* root, int key) {
        if (root == NULL || root->data.rollNo == key)
            return root;
        if (key < root->data.rollNo)
            return search(root->left, key);
        else
            return search(root->right, key);
    }

    void saveToFile(Node* root, ofstream& outFile) {
        if (root) {
            saveToFile(root->left, outFile);
            outFile << root->data.toFileString() << endl;
            saveToFile(root->right, outFile);
        }
    }

    void loadFromFile(Node*& root, string filename) {
        ifstream inFile(filename);
        string line;
        while (getline(inFile, line)) {
            Student s = Student::fromFileString(line);
            root = insert(root, s);
        }
        inFile.close();
    }
};

int main() {
    AVL tree;
    Node* root = NULL;
    int choice;

    do {
        cout << "\nStudent Management using AVL Tree\n";
        cout << "1. Insert Student\n";
        cout << "2. Delete Student\n";
        cout << "3. Display All (Inorder)\n";
        cout << "4. Search Student\n";
        cout << "5. Save to File\n";
        cout << "6. Load from File\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            int roll, age;
            float cgpa;
            string name, dept;
            cout << "Enter Roll No: ";
            cin >> roll;
            cin.ignore();
            cout << "Enter Name: ";
            getline(cin, name);
            cout << "Enter Age: ";
            cin >> age;
            cin.ignore();
            cout << "Enter Department: ";
            getline(cin, dept);
            cout << "Enter CGPA: ";
            cin >> cgpa;

            Student s(roll, name, age, dept, cgpa);
            root = tree.insert(root, s);
            cout << "Student inserted successfully.\n";

        } else if (choice == 2) {
            int roll;
            cout << "Enter Roll No to delete: ";
            cin >> roll;
            root = tree.deleteNode(root, roll);
            cout << "Deleted (if exists).\n";

        } else if (choice == 3) {
            cout << "\n--- Student List ---\n";
            tree.inorder(root);

        } else if (choice == 4) {
            int roll;
            cout << "Enter Roll No to search: ";
            cin >> roll;
            Node* result = tree.search(root, roll);
            if (result) {
                cout << "Student Found:\n";
                result->data.display();
            } else {
                cout << "Student not found.\n";
            }

        } else if (choice == 5) {
            ofstream outFile("students.txt");
            tree.saveToFile(root, outFile);
            outFile.close();
            cout << "Saved to students.txt\n";

        } else if (choice == 6) {
            root = NULL;  // Clear existing tree
            tree.loadFromFile(root, "students.txt");
            cout << "Loaded from students.txt\n";
        }

    } while (choice != 0);

    return 0;
}
