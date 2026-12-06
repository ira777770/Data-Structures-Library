#include "test.hpp"

#include <algorithm>
#include <functional>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

#include "../container/container.hpp"
#include "../container/dictionary.hpp"
#include "../container/linear.hpp"
#include "../container/mappable.hpp"
#include "../container/testable.hpp"
#include "../container/traversable.hpp"

#include "../heap/vec/heapvec.hpp"
#include "../list/list.hpp"
#include "../pq/heap/pqheap.hpp"
#include "../set/lst/setlst.hpp"
#include "../set/vec/setvec.hpp"
#include "../vector/vector.hpp"

namespace mytest {

    using std::cin;
    using std::cout;
    using std::endl;
    using std::string;

    static std::mt19937 gen(std::random_device{}());

    static int randInt(int a, int b) {
        std::uniform_int_distribution<int> d(a, b);
        return d(gen);
    }

    template <typename T>
    T randValue();

    template <>
    int randValue<int>() { return randInt(-20, 50); }

    template <>
    float randValue<float>() {
        std::uniform_real_distribution<float> d(-20.0f, 50.0f);
        return d(gen);
    }

    template <>
    double randValue<double>() {
        std::uniform_real_distribution<double> d(-20.0, 50.0);
        return d(gen);
    }

    template <>
    std::string randValue<std::string>() {
        static const char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        std::uniform_int_distribution<int> d(0, 25);
        int len = randInt(1, 6);
        std::string s;
        s.reserve((unsigned long)len);
        for (int i = 0; i < len; ++i) {
            s += letters[d(gen)];
        }
        return s;
    }

    template <typename Data>
    static void PrintElem(const Data& x) {
        cout << x << " ";
    }

    template <typename Data>
    static Data FoldAdd(const Data& x, const Data& acc) {
        return acc + x;
    }

    static std::string FoldConcat(const std::string& x, const std::string& acc) {
        return acc + x;
    }

    template <typename Data>
    static void MapIncrement(Data& x) {
        ++x;
    }

    static void MapExclaim(std::string& s) {
        s += "!";
    }

    static void FlushInput() {
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    static int AskInt(const std::string& msg, int lo, int hi) {
        int value;
        cout << msg;
        while (!(cin >> value) || value < lo || value > hi) {
            FlushInput();
            cout << "Invalid input. " << msg;
        }
        return value;
    }

    static unsigned long AskSize(const std::string& msg) {
        unsigned long n;
        cout << msg;
        while (!(cin >> n)) {
            FlushInput();
            cout << "Invalid input. " << msg;
        }
        return n;
    }
    template <typename Data, typename Cont>
    static void PrintExistsIfSupported(const Cont& cont) {
        if constexpr (std::is_base_of_v<lasd::TestableContainer<Data>, Cont>) {
            Data probe = randValue<Data>();
            cout << "Exists(" << probe << "): " << (cont.Exists(probe) ? "true" : "false") << endl;
        }
        else {
            cout << "Exists: not supported by this structure" << endl;
        }
    }
    template <typename Data, typename Cont>
    static void TestCommon(
        const lasd::PreOrderTraversableContainer<Data>& trav,
        const Cont& cont,
        const lasd::Container& base) {

        cout << "\n=== Common operations ===\n";
        cout << "Empty: " << (base.Empty() ? "true" : "false") << endl;
        cout << "Size : " << base.Size() << endl;

        PrintExistsIfSupported<Data>(cont);

        cout << "Traverse (pre-order): ";
        trav.Traverse(&PrintElem<Data>);
        cout << endl;

        if constexpr (std::is_same_v<Data, std::string>) {
            using FF = typename lasd::TraversableContainer<Data>::template FoldFun<std::string>;
            FF f = &FoldConcat;
            cout << "Fold (concatenate): "
                << trav.template PreOrderFold<std::string>(f, std::string{})
                << endl;
        }
        else {
            using FF = typename lasd::TraversableContainer<Data>::template FoldFun<Data>;
            FF f = &FoldAdd<Data>;
            cout << "Fold (sum): "
                << trav.template PreOrderFold<Data>(f, Data{})
                << endl;
        }
    }
    template <typename Data>
    static void TestLinear(const lasd::LinearContainer<Data>& lin) {

        cout << "\n=== Linear access ===\n";

        if (lin.Empty()) {
            cout << "The container is empty.\n";
            return;
        }

        cout << "Front: " << lin.Front() << endl;
        cout << "Back : " << lin.Back() << endl;

        unsigned long idx = (unsigned long)randInt(0, (int)lin.Size() - 1);
        cout << "Element at index [" << idx << "]: " << lin[idx] << endl;
    }

    template <typename Cont>
    static void TestCopyMove(const Cont& c) {

        cout << "\n=== Copy / Move / Compare ===\n";

        Cont copy(c);
        cout << "Copy equals original: " << (copy == c ? "true" : "false") << endl;

        Cont assign;
        assign = c;
        cout << "Copy assignment equals original: " << (assign == c ? "true" : "false") << endl;

        Cont moved(std::move(copy));
        cout << "Move constructor keeps size: " << (moved.Size() == c.Size() ? "true" : "false") << endl;

        Cont moveAssign;
        moveAssign = std::move(assign);
        cout << "Move assignment keeps size: " << (moveAssign.Size() == c.Size() ? "true" : "false") << endl;

        Cont cleared(c);
        cleared.Clear();
        cout << "Inequality after Clear: " << (cleared != c ? "true" : "false") << endl;
    }

    template <typename Data>
    static void RunVector(unsigned long n) {

        cout << "\n\n==============================\n";
        cout << "          VECTOR TEST         \n";
        cout << "==============================\n";

        lasd::Vector<Data> v;
        v.Resize(n);

        for (unsigned long i = 0; i < n; ++i) {
            v[i] = randValue<Data>();
        }

        TestCommon<Data>(v, v, v);
        TestLinear<Data>(v);

        cout << "\n=== Map ===\n";
        if constexpr (std::is_same_v<Data, std::string>) {
            v.Map(&MapExclaim);
        }
        else {
            v.Map(&MapIncrement<Data>);
        }

        cout << "After Map: ";
        v.Traverse(&PrintElem<Data>);
        cout << endl;

        cout << "\n=== Resize ===\n";
        v.Resize(n + 5);
        cout << "New size: " << v.Size() << endl;

        TestCopyMove(v);

        cout << "\n=== Clear ===\n";
        v.Clear();
        cout << "Empty after Clear: " << (v.Empty() ? "true" : "false") << endl;
    }

    template <typename Data>
    static void RunList(unsigned long n) {

        cout << "\n\n==============================\n";
        cout << "           LIST TEST          \n";
        cout << "==============================\n";

        lasd::List<Data> l;

        for (unsigned long i = 0; i < n; ++i) {
            l.InsertAtBack(randValue<Data>());
        }

        TestCommon<Data>(l, l, l);
        TestLinear<Data>(l);

        cout << "\n=== Map ===\n";
        if constexpr (std::is_same_v<Data, std::string>) {
            l.Map(&MapExclaim);
        }
        else {
            l.Map(&MapIncrement<Data>);
        }

        cout << "After Map: ";
        l.Traverse(&PrintElem<Data>);
        cout << endl;

        cout << "\n=== List-specific operations ===\n";

        l.InsertAtFront(randValue<Data>());
        l.InsertAtBack(randValue<Data>());

        if (!l.Empty()) l.RemoveFromFront();
        if (!l.Empty()) l.RemoveFromBack();

        if (!l.Empty()) cout << "FrontNRemove: " << l.FrontNRemove() << endl;
        if (!l.Empty()) cout << "BackNRemove : " << l.BackNRemove() << endl;

        TestCopyMove(l);

        cout << "\n=== Clear ===\n";
        l.Clear();
        cout << "Empty after Clear: " << (l.Empty() ? "true" : "false") << endl;
    }

    template <typename SetType, typename Data>
    static void RunSet(unsigned long n) {

        cout << "\n\n==============================\n";
        cout << "            SET TEST          \n";
        cout << "==============================\n";

        SetType s;

        for (unsigned long i = 0; i < n; ++i) {
            s.Insert(randValue<Data>());
        }

        TestCommon<Data>(s, s, s);

        if constexpr (std::is_base_of_v<lasd::LinearContainer<Data>, SetType>) {
            TestLinear<Data>(static_cast<const lasd::LinearContainer<Data>&>(s));
        }

        cout << "\n=== Set-specific operations ===\n";

        if (!s.Empty()) {
            cout << "Min: " << s.Min() << endl;
            cout << "Max: " << s.Max() << endl;
        }

        if (!s.Empty()) { s.RemoveMin(); cout << "RemoveMin executed.\n"; }
        if (!s.Empty()) { s.RemoveMax(); cout << "RemoveMax executed.\n"; }

        if (!s.Empty()) {
            try { cout << "MinNRemove: " << s.MinNRemove() << endl; }
            catch (...) { cout << "MinNRemove failed.\n"; }
        }
        if (!s.Empty()) {
            try { cout << "MaxNRemove: " << s.MaxNRemove() << endl; }
            catch (...) { cout << "MaxNRemove failed.\n"; }
        }

        Data x = randValue<Data>();
        cout << "\nInsert(" << x << ")\n";
        s.Insert(x);
        cout << "Exists(" << x << "): " << (s.Exists(x) ? "true" : "false") << endl;

        cout << "Remove(" << x << ")\n";
        s.Remove(x);
        cout << "Exists(" << x << "): " << (s.Exists(x) ? "true" : "false") << endl;

        Data pivot = randValue<Data>();
        cout << "\nPivot value: " << pivot << endl;

        try { cout << "Predecessor: " << s.Predecessor(pivot) << endl; }
        catch (...) { cout << "Predecessor not found.\n"; }

        try { cout << "Successor: " << s.Successor(pivot) << endl; }
        catch (...) { cout << "Successor not found.\n"; }

        try { cout << "PredecessorNRemove: " << s.PredecessorNRemove(pivot) << endl; }
        catch (...) { cout << "PredecessorNRemove failed.\n"; }

        try { cout << "SuccessorNRemove: " << s.SuccessorNRemove(pivot) << endl; }
        catch (...) { cout << "SuccessorNRemove failed.\n"; }

        try { s.RemovePredecessor(pivot); cout << "RemovePredecessor executed.\n"; }
        catch (...) { cout << "RemovePredecessor failed.\n"; }

        try { s.RemoveSuccessor(pivot); cout << "RemoveSuccessor executed.\n"; }
        catch (...) { cout << "RemoveSuccessor failed.\n"; }

        TestCopyMove(s);

        cout << "\n=== Clear ===\n";
        s.Clear();
        cout << "Empty after Clear: " << (s.Empty() ? "true" : "false") << endl;
    }

    template <typename Data>
    static void RunHeapVec(unsigned long n) {

        cout << "\n\n==============================\n";
        cout << "          HEAPVEC TEST        \n";
        cout << "==============================\n";

        lasd::Vector<Data> v(n);
        for (unsigned long i = 0; i < n; ++i) v[i] = randValue<Data>();

        lasd::HeapVec<Data> h(v);

        TestCommon<Data>(h, h, h);
        TestLinear<Data>(static_cast<const lasd::LinearContainer<Data>&>(h));

        cout << "\n=== Heap property checks ===\n";
        cout << "IsHeap (initial): " << (h.IsHeap() ? "true" : "false") << endl;

        if (h.Size() >= 2) {
            std::swap(h[0], h[h.Size() - 1]);
            cout << "IsHeap (after manual swap): " << (h.IsHeap() ? "true" : "false") << endl;
            h.Heapify();
            cout << "IsHeap (after Heapify): " << (h.IsHeap() ? "true" : "false") << endl;
        }

        cout << "\n=== HeapSort (Sort) ===\n";
        h.Sort();

        bool sorted = true;
        for (unsigned long i = 1; i < h.Size(); ++i) {
            if (h[i] < h[i - 1]) { sorted = false; break; }
        }
        cout << "Sorted ascending: " << (sorted ? "true" : "false") << endl;

        TestCopyMove(h);

        cout << "\n=== Clear ===\n";
        h.Clear();
        cout << "Empty after Clear: " << (h.Empty() ? "true" : "false") << endl;
    }

    template <typename PQT, typename Data>
    static constexpr bool HasChangeIndex =
        std::is_invocable_v<decltype(
            std::declval<PQT&>().Change(
                std::declval<unsigned long>(),
                std::declval<const Data&>()
            )
            )> ||
        std::is_invocable_v<decltype(
            std::declval<PQT&>().Change(
                std::declval<unsigned long>(),
                std::declval<Data&&>()
            )
            )>;

    template <typename Data>
    static void RunPQHeap(unsigned long n) {

        cout << "\n\n==============================\n";
        cout << "           PQHEAP TEST        \n";
        cout << "==============================\n";

        lasd::PQHeap<Data> pq;

        cout << "\n=== Insert ===\n";
        for (unsigned long i = 0; i < n; ++i) pq.Insert(randValue<Data>());

        TestCommon<Data>(pq, pq, pq);
        TestLinear<Data>(static_cast<const lasd::LinearContainer<Data>&>(pq));

        cout << "\n=== Tip / RemoveTip / TipNRemove ===\n";
        if (!pq.Empty()) cout << "Tip: " << pq.Tip() << endl;

        if (!pq.Empty()) {
            Data x = pq.TipNRemove();
            cout << "TipNRemove: " << x << endl;
            cout << "Size after TipNRemove: " << pq.Size() << endl;
        }

        if (!pq.Empty()) {
            pq.RemoveTip();
            cout << "RemoveTip executed. Size: " << pq.Size() << endl;
        }

        cout << "\n=== Change priority ===\n";
        if (!pq.Empty()) {
            Data newv = randValue<Data>();

            if constexpr (HasChangeIndex<lasd::PQHeap<Data>, Data>) {
                unsigned long idx = (unsigned long)randInt(0, (int)pq.Size() - 1);
                cout << "Change at index " << idx << " to " << newv << endl;
                pq.Change(idx, newv);
            }
            else {

                cout << "Change tip (index 0) to " << newv << endl;
                pq.Change(0, newv);
            }

            cout << "New Tip: " << pq.Tip() << endl;
        }

        TestCopyMove(pq);

        cout << "\n=== Clear ===\n";
        pq.Clear();
        cout << "Empty after Clear: " << (pq.Empty() ? "true" : "false") << endl;
    }

    template <typename Data>
    static void RunChosen(Structure st, unsigned long n) {
        switch (st) {
        case Structure::Vector:  RunVector<Data>(n); break;
        case Structure::List:    RunList<Data>(n); break;
        case Structure::SetVec:  RunSet<lasd::SetVec<Data>, Data>(n); break;
        case Structure::SetLst:  RunSet<lasd::SetLst<Data>, Data>(n); break;
        case Structure::HeapVec: RunHeapVec<Data>(n); break;
        case Structure::PQHeap:  RunPQHeap<Data>(n); break;
        }
    }

    void mytest() {

        cout << "\n==============================\n";
        cout << "           TEST MENU          \n";
        cout << "==============================\n";

        while (true) {

            int s = AskInt(
                "\nSelect a data structure:\n"
                "  1) Vector\n"
                "  2) List\n"
                "  3) SetVec\n"
                "  4) SetLst\n"
                "  5) HeapVec\n"
                "  6) PQHeap\n"
                "  0) Exit\n"
                "Choice: ",
                0, 6
            );

            if (s == 0) break;

            int t = AskInt(
                "\nSelect a data type:\n"
                "  1) int\n"
                "  2) float\n"
                "  3) double\n"
                "  4) string\n"
                "Choice: ",
                1, 4
            );

            unsigned long n = AskSize("\nEnter the number of elements: ");

            Structure st = (Structure)s;
            DataType dt = (DataType)t;

            switch (dt) {
            case DataType::Int:    RunChosen<int>(st, n); break;
            case DataType::Float:  RunChosen<float>(st, n); break;
            case DataType::Double: RunChosen<double>(st, n); break;
            case DataType::String: RunChosen<std::string>(st, n); break;
            }
        }

        cout << "\nAll tests completed.\n";
    }

    void mytestVector() { RunVector<int>(10); }
    void mytestList() { RunList<int>(10); }
    void mytestSetVec() { RunSet<lasd::SetVec<int>, int>(10); }
    void mytestSetLst() { RunSet<lasd::SetLst<int>, int>(10); }
    void mytestHeapVec() { RunHeapVec<int>(10); }
    void mytestPQHeap() { RunPQHeap<int>(10); }

} // namespace mytest
