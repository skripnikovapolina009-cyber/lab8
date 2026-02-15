// lab8.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
#include <iostream>
#include <cstdlib>   
#include <ctime>     

using namespace std;

// ============================================================================
// Упражнение 2 (часть: функция с ссылкой и указателем)
// ============================================================================
void modifyValues(int& ref, int* ptr) {
    ref = 100;        // изменяем значение первого аргумента через ссылку
    *ptr = 200;       // изменяем значение второго аргумента через указатель
}

void demoModifyValues() {
    cout << "\n--- Упражнение 2: передача по ссылке и через указатель ---\n";
    int a = 1, b = 2;
    cout << "До: a = " << a << ", b = " << b << endl;
    modifyValues(a, &b);
    cout << "После: a = " << a << ", b = " << b << endl;
}

// ============================================================================
// Упражнение 3 : 4 варианта заполнения массива квадратами индексов
// ============================================================================
const int SIZE = 10;

// 1. Статический массив, индексная адресация
void variant1() {
    int arr[SIZE];
    for (int i = 0; i < SIZE; ++i)
        arr[i] = i * i;
    cout << "Вариант 1 (статический, индексно): ";
    for (int i = 0; i < SIZE; ++i)
        cout << arr[i] << " ";
    cout << endl;
}

// 2. Статический массив, адресация через указатель (косвенная)
void variant2() {
    int arr[SIZE];
    for (int* p = arr; p < arr + SIZE; ++p)
        *p = (p - arr) * (p - arr);
    cout << "Вариант 2 (статический, указательно): ";
    for (int* p = arr; p < arr + SIZE; ++p)
        cout << *p << " ";
    cout << endl;
}

// 3. Динамический массив, индексная адресация
void variant3() {
    int* arr = new int[SIZE];
    for (int i = 0; i < SIZE; ++i)
        arr[i] = i * i;
    cout << "Вариант 3 (динамический, индексно): ";
    for (int i = 0; i < SIZE; ++i)
        cout << arr[i] << " ";
    cout << endl;
    delete[] arr;
}

// 4. Динамический массив, адресация через указатель
void variant4() {
    int* arr = new int[SIZE];
    for (int* p = arr; p < arr + SIZE; ++p)
        *p = (p - arr) * (p - arr);
    cout << "Вариант 4 (динамический, указательно): ";
    for (int* p = arr; p < arr + SIZE; ++p)
        cout << *p << " ";
    cout << endl;
    delete[] arr;
}

void demoFourVariants() {
    cout << "\n--- Упражнение 3 : заполнение массива квадратами индексов ---\n";
    variant1();
    variant2();
    variant3();
    variant4();
}

// ============================================================================
// Упражнение 3 : слияние двух упорядоченных массивов
// ============================================================================
// Вспомогательные функции для вывода
void printArrayIndex(int* arr, int size) {
    for (int i = 0; i < size; ++i)
        cout << arr[i] << " ";
}

void printArrayPointer(int* arr, int size) {
    for (int* p = arr; p < arr + size; ++p)
        cout << *p << " ";
}

void demoMerge() {
    cout << "\n--- Упражнение 3 : слияние двух упорядоченных массивов ---\n";
    srand(time(nullptr));

    
    int sizeA = 8 + rand() % 8;  // от 8 до 15
    int sizeB = 8 + rand() % 8;

    int* A = new int[sizeA];
    int* B = new int[sizeB];

   
    A[0] = rand() % 10;
    for (int i = 1; i < sizeA; ++i)
        A[i] = A[i - 1] + rand() % 5 + 1;

    B[0] = rand() % 10;
    for (int i = 1; i < sizeB; ++i)
        B[i] = B[i - 1] + rand() % 5 + 1;

    cout << "Массив A (размер " << sizeA << "): ";
    printArrayIndex(A, sizeA);
    cout << "\nМассив B (размер " << sizeB << "): ";
    printArrayPointer(B, sizeB); 
    cout << endl;

    // Слияние
    int sizeC = sizeA + sizeB;
    int* C = new int[sizeC];

    int i = 0, j = 0, k = 0;
    
    while (i < sizeA && j < sizeB) {
        if (A[i] < *(B + j)) {
            C[k++] = A[i++];
        }
        else {
            C[k++] = *(B + j++);
        }
    }
    while (i < sizeA) C[k++] = A[i++];
    while (j < sizeB) C[k++] = *(B + j++);

    cout << "Результат слияния (размер " << sizeC << "): ";
   
    printArrayPointer(C, sizeC);
    cout << endl;

    delete[] A;
    delete[] B;
    delete[] C;
}

// ============================================================================
// Упражнение 4: двусвязный самоадресуемый список
// ============================================================================
struct Node {
    int data;
    Node* prev;
    Node* next;
    Node(int val) : data(val), prev(nullptr), next(nullptr) {}
};

void demoDoublyLinkedList() {
    cout << "\n--- Упражнение 4: двусвязный список  ---\n";
    const int COUNT = 10;
    Node* head = nullptr;
    Node* tail = nullptr;

    
    for (int i = 0; i < COUNT; ++i) {
        Node* newNode = new Node(i + 1);
        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    // Вывод значений элементов списка (от начала к концу)
    cout << "Список от начала к концу: ";
    Node* current = head;
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;

    // Вывод от конца к началу 
    cout << "Список от конца к началу: ";
    current = tail;
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->prev;
    }
    cout << endl;

   
    current = head;
    while (current != nullptr) {
        Node* toDelete = current;
        current = current->next;
        delete toDelete;
    }
}


int main() {
    setlocale(LC_ALL, "Russian"); // для корректного вывода на русском 

    demoModifyValues();
    demoFourVariants();
    demoMerge();
    demoDoublyLinkedList();

    return 0;
}