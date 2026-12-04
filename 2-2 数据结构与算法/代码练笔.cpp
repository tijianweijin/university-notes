#include <stdexcept>

/*

代码练笔

本文为了练习数据结构与算法编写代码，可作示例使用。

使用C++语言标准版本：本项目使用C++语言标准版本。

*/

// 顺序表
// 建立

template <class T, int N>
class SeqList {
public:
    SeqList();
    SeqList(T a[], int n);
    int GetLength();
    T Get(int i);
    int Locate(T x);
    void Insert(int i, T x);
    T Delete(int i);
    void PrintList();
private:
    T data[N];
    int length;
};

template <class T, int N>
SeqList<T, N>::SeqList(): data{}, length(0) {
}

template <class T, int N>
SeqList<T, N>::SeqList(T a[], int n): length(n) {
    if (n < 0 || n > N) {
        throw std::out_of_range("Invalid length");
    }
    
    for (int i = 0; i < n; i++) {
        data[i] = a[i];
    }
}

template <class T, int N>
int SeqList<T, N>::GetLength() {
    return length;
}

template <class T, int N>
T SeqList<T, N>::Get(int i) {
    if (i < 0 ||  i> length) throw std::out_of_range("Index out of range");
    return data[i];
}

template <class T, int N>
int SeqList<T, N>::Locate(T x) {
    if (length == 0) throw std::out_of_range("List is empty");
    for (int i = 0; i < length; i++) {
        if (data[i] == x) return i;
    }
    throw std::out_of_range("Element not found");
}

template <class T, int N>
void SeqList<T, N>::Insert(int i, T x) {
    for (int j = length; j > i; j--) {
        data[j] = data[j - 1];
    }
    data[i] = x;
    length++;
}

// 节点

template <class T>
struct Node {
    T data;
    Node<T>* next;
};

// 初始化节点

Node<T> *p = new Node<T>;
p->data = x;
p->next = nullptr;
delete p;

// 单链表
template <class T>
class LinkList {
public:
    LinkList();
    ~LinkList();
    void Insert(T x, int i);
    int GetLength();
    T Get(int i);
    int Locate(T x);
    T Delete(int i);
private:
    Node<T>* first;
    int length;
};

// 不带头节点的单链表初始化
template <class T>
LinkList<T>::LinkList():first(nullptr), length(0) {
}

// 带头节点的单链表初始化
template<class T>
LinkList<T>::LinkList(): first(new Node<T>), length(0) {
    first->next = nullptr;
}

template <class T>
LinkList<T>::LinkList() {
    first = new Node<T>;
    first->next = nullptr;
}

// 头插法

Node<T> *p = new Node<T>;
p->data = x;
p->next = first->next;
first->next = p;

// 尾插法

Node<T> *r = first;

for (int i = 0; i < n; ++i) {
    Node<T> *p = new Node<T>;
    p->data = a[i];
    p->next = nullptr;
    r->next = p;
    r = p;
}

// 若从1到n插入，则头插法建立倒序链表，而尾插法建立顺序链表。

// 析构函数

template <class T>
LinkList<T>::~LinkList() {
    while (first != nullptr) {
        Node<T>* p = first;
        first = first->next;
        delete p;
    }
}

// 按位查找
template <class T>
T LinkList<T>::Get(int i) {
    if (i < 0 || i >= length) throw std::out_of_range("Index out of range");
    for (Node<T>* p = first->next; p != nullptr; p = p->next) {
        if (i == 0) return p->data;
        i--;
    }
    throw std::out_of_range("Index out of range");
}

// 按值查找
template <class T>
int LinkList<T>::Locate(T x) {
    int i = 0;
    for (Node<T>* p = first->next; p != nullptr; p = p->next) {
        if (p->data == x) return i;
        i++;
    }
    return -1;
}

// 删除节点

template <class T>
T LinkList<T>::Delete(int i) {
    if (i < 0 || i >= length) throw std::out_of_range("Index out of range");
    Node<T>* p = first;
    for (int j = 0; j < i; j++) {
        p = p->next;
    }
    Node<T>* q = p->next;
    T data = q->data;
    p->next = q->next;
    delete q;
    length--;
    return data;
}

// 小技巧：遍历有效数据节点时，若不带头节点应从first开始，若带头节点应从first->next开始。

// 循环链表

// 若不带头节点，则p->next=first；若带头节点，则p->next=first->next。

// 双链表
// 节点
template <class T>
struct DulNode {
    T data;
    DulNode<T>* prior, next;
};

// 前插

template <class T>
void InsertBefore(DulNode<T>* p, T x) {
    DulNode<T>* s = new DulNode<T>;
    s->data = x;
    s->next = p;
    s->prior = p->prior;
    s->prior->next = s;
    p->prior = s;
}

// 后插

template <class T>
void InsertAfter(DulNode<T>* p, T x) {
    DulNode<T>* s = new DulNode<T>;
    s->data = x;
    s->next = p->next;
    s->prior = p;
    s->next->prior = s;
    p->next = s;
}

// 删除节点p
template <class T>
T DeleteNode(DulNode<T>* p) {
    T data = p->data;
    p->prior->next = p->next;
    p->next->prior = p->prior;
    delete p;
    return data;
}

// 静态链表是由一位结构数组实现的，将数组的下标作为指针使用，数组元素的结构体中包含数据域和指针域。静态链表的特点是空间利用率高，但插入和删除操作较为复杂。

// 栈

const int STACKSIZE = 100;
template <class T>
class SeqStack {
public:
    SeqStack() : top(-1) {};
    bool Empty();
    T GetTop();
    void Push(T x);
    T Pop();
private:
    T data[STACKSIZE];
    int top;
};

template <class T>
bool SeqStack<T>::Empty() {
    return top == -1;
}

template <class T>
T SeqStack<T>::GetTop() {
    if (Empty()) throw std::out_of_range("Stack is empty");
    return data[top];
}

template <class T>
void SeqStack<T>::Push(T x) {
    if (top == STACKSIZE - 1) throw std::out_of_range("Stack overflow");
    data[++top] = x;
}

template <class T>
T SeqStack<T>::Pop() {
    if (Empty()) throw std::out_of_range("Stack is empty");
    return data[top--];
}

// 共享栈的溢出条件
top1 + 1 == top2 // 上溢条件
top1 = -1 // 下溢条件1
top2 = STACKSIZE // 下溢条件2

// 链栈

template <class T>
class LinkStack {
public:
    LinkStack(): top(nullptr), length(0) {};
    int Empty();
    T GetTop();
    void Push(T x);
    T Pop();
    ~LinkStack();
private:
    Node<T>* top;
    int length;
};

template <class T>
int LinkStack<T>::Empty() {
    return top == nullptr;
}

template <class T>
T LinkStack<T>::GetTop() {
    if (Empty()) throw std::out_of_range("Stack is empty");
    return top->data;
}

template <class T>
void LinkStack<T>::Push(T x) {
    Node<T>* p = new Node<T>;
    p->data = x;
    p->next = top;
    top = p;
    length++; 
}

template <class T>
T LinkStack<T>::Pop() {
    if (Empty()) throw std::out_of_range("Stack is empty");
    Node<T>* p = top;
    T x = p->data;
    top = top->next;
    delete p;
    length--;
    return x;
}
// 循环队列

const int QUEUESIZE = 100;
template <class T>
class CirQueue {
public:
    CirQueue():front(0), rear(0) {};
    bool Empty();
    T GetFront();
    void EnQueue(T x);
    T DeQueue();
private:
    T data[QUEUESIZE];
    int front, rear;
};

template <class T>
bool CirQueue<T>::Empty() {
    return front == rear;
}

template <class T>
T CirQueue<T>::GetFront() {
    if (Empty()) throw std::out_of_range("Queue is empty");
    return data[(front+1) % QUEUESIZE];
}

template <class T>
void CirQueue<T>::EnQueue(T x) {
    if ((rear + 1) % QUEUESIZE == front) throw std::out_of_range("Queue overflow");
    rear = (rear+1) % QUEUESIZE;
    data[rear] = x;
}

template <class T>
T CirQueue<T>::DeQueue() {
    if (Empty()) throw std::out_of_range("Queue is empty");
    front = (front+1) % QUEUESIZE;
    return data[front];
}

// 如果没有length
template <class T>
int CirQueue<T>::GetLength() {
    return (rear-front+QUEUESIZE)%QUEUESIZE;
    // 注意：%是取余操作而非取模，需要保证前操作数为正才能得到正确结果
    // 所以必须+QUEUESIZE再取余
}

// 链队列
template <class T>
class LinkQueue {
public:
    LinkQueue(): front(nullptr), rear(nullptr) {};
    bool Empty();
    T GetFront();
    void EnQueue(T x);
    T DeQueue();
    ~LinkQueue();
private:
    Node<T>* front, *rear;
};

template <class T>
bool LinkQueue<T>::Empty() {
    return front == nullptr;
}

template <class T>
T LinkQueue<T>::GetFront() {
    if (Empty()) throw std::out_of_range("Queue is empty");
    return front->data;
}

template <class T>
void LinkQueue<T>::EnQueue(T x) {
    Node<T>* p = new Node<T>;
    p->data = x;
    p->next = nullptr;

    if (rear == nullptr) {
        front = rear = p; // 注意：空队列是特殊情况，要单独讨论
    } else {
        rear->next = p;
        rear = p;
    }
}

template <class T>
T LinkQueue<T>::DeQueue() {
    if (Empty()) throw std::out_of_range("Queue is empty");
    Node<T>* p =front;
    x = p->data;
    front = front->next;
    if (front == nullptr) rear = nullptr; // 注意：空队列是特殊情况，要单独讨论
    delete p;
    return x;
}

template <class T>
LinkQueue<T>::~LinkQueue() {
    while (front != nullptr) {
        Node<T>* p = front;
        front = front->next;
        delete p;
    }
    rear = nullptr;
}

// 写法二
template <class T>
LinkQueue<T>::~LinkQueue() {
    while (front != NULL) {
        rear = front->next;
        delete front;
        front = rear;
    }
}

// 串
const int STRSIZE = 100;
class String {
public:
    String();
    int StrLength();               
    void StrAssign(const char* str); // C++风格输入字符串需要用const char*
    int StrCmp(const char* str);
    int StrIndex(const char* pattern);
private:
    char data[STRSIZE];
    int length;
}

// 构造函数
String::String(): data{}, length(0) {};

int String::StrLength() {
    return length;
}

void String::StrAssign(const char* str) {
    
}