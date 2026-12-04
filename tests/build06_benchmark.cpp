#include "structures.h"
#include <chrono>
#include <iostream>
#include <iomanip>
#include <string>

using Clock = std::chrono::steady_clock;

volatile long long sink = 0;

template <typename Function>
double measure(Function operation)
{
    auto start = Clock::now();
    operation();
    auto end = Clock::now();

    return std::chrono::duration<double, std::milli>(
        end - start).count();
}

void report(const std::string& operation,
            const std::string& complexity,
            int n, double ms)
{
    std::cout << std::left
              << std::setw(36) << operation
              << std::setw(12) << complexity
              << std::setw(10) << n
              << std::fixed << std::setprecision(9)
              << ms << " ms\n";
}

void benchmark_inventory(int n)
{
    InventoryList<int> list;

    report("InventoryList::insert", "O(1)", n,
        measure([&] {
            for (int i = 0; i < n; ++i)
                list.insert(i);
        }) / n);

    report("InventoryList::find", "O(n)", n,
        measure([&] {
            for (int i = 0; i < 100; ++i)
                sink += *list.find(n - 1);
        }) / 100);

    report("InventoryList::traverse", "O(n)", n,
        measure([&] {
            list.traverse([](int value) {
                sink += value;
            });
        }));

    report("InventoryList::size", "O(1)", n,
        measure([&] {
            for (int i = 0; i < 100000; ++i)
                sink += list.size();
        }) / 100000);

    report("InventoryList::empty", "O(1)", n,
        measure([&] {
            for (int i = 0; i < 100000; ++i)
                sink += list.empty();
        }) / 100000);

    report("InventoryList::remove", "O(n)", n,
        measure([&] {
            sink += list.remove(n - 1);
        }));

    list.insert(n - 1);

    report("InventoryList::clear", "O(n)", n,
        measure([&] {
            list.clear();
        }));
}

void benchmark_stack(int n)
{
    ActionStack<int> stack;
    int result = 0;

    report("ActionStack::push", "O(1)", n,
        measure([&] {
            for (int i = 0; i < n; ++i)
                stack.push(i);
        }) / n);

    report("ActionStack::peek", "O(1)", n,
        measure([&] {
            for (int i = 0; i < 100000; ++i)
                sink += *stack.peek();
        }) / 100000);

    report("ActionStack::size", "O(1)", n,
        measure([&] {
            for (int i = 0; i < 100000; ++i)
                sink += stack.size();
        }) / 100000);

    report("ActionStack::empty", "O(1)", n,
        measure([&] {
            for (int i = 0; i < 100000; ++i)
                sink += stack.empty();
        }) / 100000);

    report("ActionStack::pop", "O(1)", n,
        measure([&] {
            while (stack.pop(result))
                sink += result;
        }) / n);

    for (int i = 0; i < n; ++i)
        stack.push(i);

    report("ActionStack::clear", "O(n)", n,
        measure([&] {
            stack.clear();
        }));
}

void benchmark_queue(int n)
{
    TurnQueue<int> queue;
    int result = 0;

    report("TurnQueue::enqueue", "O(1)", n,
        measure([&] {
            for (int i = 0; i < n; ++i)
                queue.enqueue(i);
        }) / n);

    report("TurnQueue::peek", "O(1)", n,
        measure([&] {
            for (int i = 0; i < 100000; ++i)
                sink += *queue.peek();
        }) / 100000);

    report("TurnQueue::size", "O(1)", n,
        measure([&] {
            for (int i = 0; i < 100000; ++i)
                sink += queue.size();
        }) / 100000);

    report("TurnQueue::empty", "O(1)", n,
        measure([&] {
            for (int i = 0; i < 100000; ++i)
                sink += queue.empty();
        }) / 100000);

    report("TurnQueue::dequeue", "O(1)", n,
        measure([&] {
            while (queue.dequeue(result))
                sink += result;
        }) / n);

    for (int i = 0; i < n; ++i)
        queue.enqueue(i);

    report("TurnQueue::clear", "O(n)", n,
        measure([&] {
            queue.clear();
        }));
}

void insert_balanced(SkillTree<int, int>& tree,
                     int low, int high)
{
    if (low > high)
        return;

    int mid = low + (high - low) / 2;

    tree.insert(mid, mid);

    insert_balanced(tree, low, mid - 1);
    insert_balanced(tree, mid + 1, high);
}

void benchmark_tree(int n)
{
    SkillTree<int, int> tree;

    report("SkillTree::insert (balanced)", "O(log n)", n,
        measure([&] {
            insert_balanced(tree, 0, n - 1);
        }) / n);

    report("SkillTree::find (balanced)", "O(log n)", n,
        measure([&] {
            for (int i = 0; i < 100000; ++i)
                sink += *tree.find(i % n);
        }) / 100000);

    report("SkillTree::traverse_recursive", "O(n)", n,
        measure([&] {
            tree.traverse_recursive([](int key, int value) {
                sink += key + value;
            });
        }));

    report("SkillTree::traverse_iterative", "O(n)", n,
        measure([&] {
            tree.traverse_iterative([](int key, int value) {
                sink += key + value;
            });
        }));

    report("SkillTree::size", "O(1)", n,
        measure([&] {
            for (int i = 0; i < 100000; ++i)
                sink += tree.size();
        }) / 100000);

    report("SkillTree::empty", "O(1)", n,
        measure([&] {
            for (int i = 0; i < 100000; ++i)
                sink += tree.empty();
        }) / 100000);

    report("SkillTree::clear", "O(n)", n,
        measure([&] {
            tree.clear();
        }));

    report("SkillTree::insert (sorted)", "O(n)", n,
        measure([&] {
            for (int i = 0; i < n; ++i)
                tree.insert(i, i);
        }) / n);

    report("SkillTree::find (sorted)", "O(n)", n,
        measure([&] {
            for (int i = 0; i < 100; ++i)
                sink += *tree.find(n - 1);
        }) / 100);

    report("SkillTree::iterative (sorted)", "O(n)", n,
        measure([&] {
            tree.traverse_iterative([](int key, int value) {
                sink += key + value;
            });
        }));
}

int main()
{
    const int sizes[] = {1000, 10000, 100000};

    std::cout << "Build 06 - Structure Benchmarks\n";
    std::cout << "Times in milliseconds per operation\n";

    for (int n : sizes)
    {
        std::cout << "\nInput size: " << n << "\n";
        std::cout << std::string(75, '=') << '\n';

        benchmark_inventory(n);
        benchmark_stack(n);
        benchmark_queue(n);
        benchmark_tree(n);
    }

    return 0;
}
