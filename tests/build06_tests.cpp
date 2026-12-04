#include "structures.h"
#include "dungeon_delve.h"
#include <iostream>
#include <string>
#include <vector>

static int passed = 0;
static int failed = 0;

void check(bool condition, const char* message)
{
    if (condition)
    {
        ++passed;
        std::cout << "ok - " << message << '\n';
    }
    else
    {
        ++failed;
        std::cout << "FAIL - " << message << '\n';
    }
}

// ===========================================================================
// InventoryList tests
// ===========================================================================

void test_inventory()
{
    std::cout << "\nInventoryList\n";

    InventoryList<int> inventory;

    check(inventory.empty(), "starts empty");
    check(inventory.size() == 0, "initial size is zero");
    check(inventory.find(10) == nullptr, "find on empty list");
    check(!inventory.remove(10), "remove from empty list");

    inventory.insert(10);
    inventory.insert(20);
    inventory.insert(30);

    check(inventory.size() == 3, "three items inserted");
    check(inventory.find(20) != nullptr, "find existing item");
    check(inventory.find(99) == nullptr, "missing item");

    std::vector<int> values;

    inventory.traverse([&](int value) {
        values.push_back(value);
    });

    check(values == std::vector<int>{10, 20, 30},
          "traversal preserves insertion order");

    check(inventory.remove(20), "remove middle item");
    check(inventory.find(20) == nullptr, "removed item is gone");
    check(inventory.remove(10), "remove head");
    check(inventory.remove(30), "remove tail");
    check(inventory.empty(), "empty after removals");

    inventory.insert(40);

    check(inventory.find(40) != nullptr,
          "insert after removing all items");

    inventory.clear();

    check(inventory.empty(), "clear empties inventory");
    check(inventory.size() == 0, "clear resets size");
}

// ===========================================================================
// ActionStack tests
// ===========================================================================

void test_action_stack()
{
    std::cout << "\nActionStack\n";

    ActionStack<int> actions;
    int result = 0;

    check(actions.empty(), "starts empty");
    check(actions.peek() == nullptr, "peek on empty stack");
    check(!actions.pop(result), "pop on empty stack");

    actions.push(10);
    actions.push(20);
    actions.push(30);

    check(actions.size() == 3, "three actions pushed");
    check(actions.peek() && *actions.peek() == 30,
          "peek returns newest action");

    check(actions.pop(result) && result == 30,
          "undo newest action first");

    check(actions.pop(result) && result == 20,
          "undo second action");

    check(actions.pop(result) && result == 10,
          "undo oldest action last");

    check(actions.empty(), "empty after all pops");

    actions.push(40);
    actions.clear();

    check(actions.empty(), "clear empties stack");
    check(actions.size() == 0, "clear resets size");
}

// ===========================================================================
// TurnQueue tests
// ===========================================================================

void test_turn_queue()
{
    std::cout << "\nTurnQueue\n";

    TurnQueue<int> turns;
    int result = 0;

    check(turns.empty(), "starts empty");
    check(turns.peek() == nullptr, "peek on empty queue");
    check(!turns.dequeue(result), "dequeue on empty queue");

    turns.enqueue(10);
    turns.enqueue(20);
    turns.enqueue(30);

    check(turns.size() == 3, "three turns enqueued");
    check(turns.peek() && *turns.peek() == 10,
          "peek returns first turn");

    check(turns.dequeue(result) && result == 10,
          "first turn removed first");

    check(turns.dequeue(result) && result == 20,
          "second turn removed second");

    check(turns.dequeue(result) && result == 30,
          "third turn removed third");

    check(turns.empty(), "empty after all dequeues");

    turns.enqueue(40);

    check(turns.dequeue(result) && result == 40,
          "queue reusable after becoming empty");

    turns.enqueue(50);
    turns.clear();

    check(turns.empty(), "clear empties queue");
    check(turns.size() == 0, "clear resets size");
}

// ===========================================================================
// SkillTree tests
// ===========================================================================

void test_skill_tree()
{
    std::cout << "\nSkillTree\n";

    SkillTree<int, std::string> tree;

    check(tree.empty(), "starts empty");
    check(tree.find(10) == nullptr, "find on empty tree");

    int visits = 0;

    tree.traverse_recursive([&](int, const std::string&) {
        ++visits;
    });

    tree.traverse_iterative([&](int, const std::string&) {
        ++visits;
    });

    check(visits == 0, "empty traversals visit nothing");

    check(tree.insert(4, "Four"), "insert root");
    check(tree.insert(2, "Two"), "insert left child");
    check(tree.insert(6, "Six"), "insert right child");
    check(tree.insert(1, "One"), "insert key 1");
    check(tree.insert(3, "Three"), "insert key 3");
    check(tree.insert(5, "Five"), "insert key 5");
    check(tree.insert(7, "Seven"), "insert key 7");

    check(tree.size() == 7, "seven nodes inserted");
    check(!tree.insert(4, "Duplicate"), "duplicate rejected");
    check(tree.size() == 7, "duplicate does not change size");

    check(tree.find(5) && *tree.find(5) == "Five",
          "find existing key");

    check(tree.find(99) == nullptr, "missing key");

    std::vector<int> recursive;
    std::vector<int> iterative;

    tree.traverse_recursive([&](int key, const std::string&) {
        recursive.push_back(key);
    });

    tree.traverse_iterative([&](int key, const std::string&) {
        iterative.push_back(key);
    });

    check(recursive == std::vector<int>{1, 2, 3, 4, 5, 6, 7},
          "recursive traversal is sorted");

    check(recursive == iterative,
          "both traversals produce identical order");

    tree.clear();

    check(tree.empty(), "clear empties tree");
    check(tree.size() == 0, "clear resets size");

    tree.insert(10, "Ten");

    check(tree.find(10) != nullptr, "tree reusable after clear");
}

// ===========================================================================
// Degenerate tree tests
// ===========================================================================

void test_degenerate_trees()
{
    std::cout << "\nDegenerate trees\n";

    SkillTree<int, int> ascending;
    SkillTree<int, int> descending;

    for (int i = 1; i <= 100; ++i)
        ascending.insert(i, i);

    for (int i = 100; i >= 1; --i)
        descending.insert(i, i);

    std::vector<int> a_recursive;
    std::vector<int> a_iterative;
    std::vector<int> d_recursive;
    std::vector<int> d_iterative;

    ascending.traverse_recursive([&](int key, int) {
        a_recursive.push_back(key);
    });

    ascending.traverse_iterative([&](int key, int) {
        a_iterative.push_back(key);
    });

    descending.traverse_recursive([&](int key, int) {
        d_recursive.push_back(key);
    });

    descending.traverse_iterative([&](int key, int) {
        d_iterative.push_back(key);
    });

    check(a_recursive.size() == 100,
          "ascending traversal visits all nodes");

    check(d_recursive.size() == 100,
          "descending traversal visits all nodes");

    check(a_recursive == a_iterative,
          "ascending traversals agree");

    check(d_recursive == d_iterative,
          "descending traversals agree");

    check(a_recursive == d_recursive,
          "both spines produce identical order");
}

// ===========================================================================
// Large structure cleanup tests
// ===========================================================================

void test_large_cleanup()
{
    std::cout << "\nLarge structure cleanup\n";

    InventoryList<int> inventory;
    ActionStack<int> actions;
    TurnQueue<int> turns;
    SkillTree<int, int> tree;

    for (int i = 0; i < 100000; ++i)
    {
        inventory.insert(i);
        actions.push(i);
        turns.enqueue(i);
    }

    check(inventory.size() == 100000, "large inventory");
    check(actions.size() == 100000, "large action stack");
    check(turns.size() == 100000, "large turn queue");

    inventory.clear();
    actions.clear();
    turns.clear();

    check(inventory.empty(), "large inventory cleanup");
    check(actions.empty(), "large stack cleanup");
    check(turns.empty(), "large queue cleanup");

    for (int i = 0; i < 2000; ++i)
        tree.insert(i, i);

    tree.clear();

    check(tree.empty(), "degenerate tree cleanup");
}

void test_combat_undo()
{
    std::cout << "\nCombat undo\n";

    HeroPtr hero = make_hero("Test", 100, 100, 0);

    Wave wave;
    wave.push_back(make_monster(
        "Goblin", "Goblin", 20, 5, 0, 0, ABIL_NONE));

    ActionStack<CombatAction> history;

    check(!undo_combat_action(history), "undo empty history");

    run_hero_round(wave, *hero, 0, history);

    check(history.size() == 1, "attack recorded");
    check(wave[0]->hp == 0, "monster defeated");
    check(wave[0]->is_dead == 1, "monster marked dead");

    check(undo_combat_action(history), "undo succeeds");
    check(wave[0]->hp == 20, "undo restores HP");
    check(wave[0]->is_dead == 0, "undo revives monster");
    check(history.empty(), "undo removes action");
    run_hero_round(wave, *hero, 0, history);
check(history.size() == 1, "first action recorded");

wave.push_back(make_monster(
    "Orc", "Orc", 30, 5, 0, 0, ABIL_NONE));

run_hero_round(wave, *hero, 0, history);
check(history.size() == 2, "second action recorded");

check(undo_combat_action(history), "undo second action");
check(wave[1]->hp == 30, "second monster restored");
check(wave[0]->hp == 0, "first monster remains defeated");

check(undo_combat_action(history), "undo first action");
check(wave[0]->hp == 20, "first monster restored");
check(history.empty(), "all actions undone");
}

// ===========================================================================
// Test runner
// ===========================================================================

int main()
{
    test_inventory();
    test_action_stack();
    test_turn_queue();
    test_skill_tree();
    test_degenerate_trees();
    test_large_cleanup();
    test_combat_undo();

    std::cout << "\n========================================\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "========================================\n";

    return failed == 0 ? 0 : 1;
}
