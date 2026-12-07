#include "Array.h"
#include "ForwardList.h"
#include "LinkedList.h"
#include "Queue.h"
#include "Stack.h"
#include "AvlTree.h"
#include "HashTable.h"
#include <fstream>
#include <iostream>

int main() {
    Array arr1;
    arr1.PushBack("Apple");
    arr1.PushBack("Banana");

    std::ofstream arrBinOut("arr.bin", std::ios::binary);
    arr1.SaveBin(arrBinOut);
    arrBinOut.close();

    std::ofstream arrTxtOut("arr.txt");
    arr1.SaveText(arrTxtOut);
    arrTxtOut.close();

    Array arr2;
    std::ifstream arrBinIn("arr.bin", std::ios::binary);
    arr2.LoadBin(arrBinIn);
    arrBinIn.close();
    arr2.Read();

    Array arr3;
    std::ifstream arrTxtIn("arr.txt");
    arr3.LoadText(arrTxtIn);
    arrTxtIn.close();
    arr3.Read();


    ForwardList flist1;
    flist1.PushBack("One");
    flist1.PushBack("Two");

    std::ofstream flBinOut("flist.bin", std::ios::binary);
    flist1.SaveBin(flBinOut);
    flBinOut.close();

    std::ofstream flTxtOut("flist.txt");
    flist1.SaveText(flTxtOut);
    flTxtOut.close();

    ForwardList flist2;
    std::ifstream flBinIn("flist.bin", std::ios::binary);
    flist2.LoadBin(flBinIn);
    flBinIn.close();
    flist2.Read();

    ForwardList flist3;
    std::ifstream flTxtIn("flist.txt");
    flist3.LoadText(flTxtIn);
    flTxtIn.close();
    flist3.Read();


    LinkedList llist1;
    llist1.PushBack("X");
    llist1.PushBack("Y");

    std::ofstream llBinOut("llist.bin", std::ios::binary);
    llist1.SaveBin(llBinOut);
    llBinOut.close();

    std::ofstream llTxtOut("llist.txt");
    llist1.SaveText(llTxtOut);
    llTxtOut.close();

    LinkedList llist2;
    std::ifstream llBinIn("llist.bin", std::ios::binary);
    llist2.LoadBin(llBinIn);
    llBinIn.close();
    llist2.Read();

    LinkedList llist3;
    std::ifstream llTxtIn("llist.txt");
    llist3.LoadText(llTxtIn);
    llTxtIn.close();
    llist3.Read();


    Queue q1;
    q1.Push("First");
    q1.Push("Second");

    std::ofstream qBinOut("queue.bin", std::ios::binary);
    q1.SaveBin(qBinOut);
    qBinOut.close();

    std::ofstream qTxtOut("queue.txt");
    q1.SaveText(qTxtOut);
    qTxtOut.close();

    Queue q2;
    std::ifstream qBinIn("queue.bin", std::ios::binary);
    q2.LoadBin(qBinIn);
    qBinIn.close();
    q2.Read();

    Queue q3;
    std::ifstream qTxtIn("queue.txt");
    q3.LoadText(qTxtIn);
    qTxtIn.close();
    q3.Read();


    Stack st1;
    st1.Push("Bottom");
    st1.Push("Top");

    std::ofstream stBinOut("stack.bin", std::ios::binary);
    st1.SaveBin(stBinOut);
    stBinOut.close();

    std::ofstream stTxtOut("stack.txt");
    st1.SaveText(stTxtOut);
    stTxtOut.close();

    Stack st2;
    std::ifstream stBinIn("stack.bin", std::ios::binary);
    st2.LoadBin(stBinIn);
    stBinIn.close();
    st2.Read();

    Stack st3;
    std::ifstream stTxtIn("stack.txt");
    st3.LoadText(stTxtIn);
    stTxtIn.close();
    st3.Read();


    AvlTree tree1;
    tree1.Insert(10);
    tree1.Insert(5);
    tree1.Insert(15);

    std::ofstream treeBinOut("tree.bin", std::ios::binary);
    tree1.SaveBin(treeBinOut);
    treeBinOut.close();

    std::ofstream treeTxtOut("tree.txt");
    tree1.SaveText(treeTxtOut);
    treeTxtOut.close();

    AvlTree tree2;
    std::ifstream treeBinIn("tree.bin", std::ios::binary);
    tree2.LoadBin(treeBinIn);
    treeBinIn.close();
    tree2.Read();

    AvlTree tree3;
    std::ifstream treeTxtIn("tree.txt");
    tree3.LoadText(treeTxtIn);
    treeTxtIn.close();
    tree3.Read();


    HashTable ht1(16, HashTable::Method::LINEAR);
    ht1.Insert("A", "1");
    ht1.Insert("B", "2");

    std::ofstream htBinOut("hash.bin", std::ios::binary);
    ht1.SaveBin(htBinOut);
    htBinOut.close();

    std::ofstream htTxtOut("hash.txt");
    ht1.SaveText(htTxtOut);
    htTxtOut.close();

    HashTable ht2;
    std::ifstream htBinIn("hash.bin", std::ios::binary);
    ht2.LoadBin(htBinIn);
    htBinIn.close();

    HashTable ht3;
    std::ifstream htTxtIn("hash.txt");
    ht3.LoadText(htTxtIn);
    htTxtIn.close();

    std::string val;
    ht2.Find("A", val);
    std::cout << val << std::endl;
    ht3.Find("A", val);
    std::cout << val << std::endl;

    return 0;
}