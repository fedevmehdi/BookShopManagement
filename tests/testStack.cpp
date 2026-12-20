// Phase 2 - Stack behavior.
#include <cassert>
#include <sstream>

#include "data_structures/Stack.h"

int main() {
    Stack<int> stack;
    assert(stack.isEmpty() && stack.getSize() == 0);

    bool emptyPop = false;
    try {
        stack.pop();
    } catch (const std::out_of_range&) {
        emptyPop = true;
    }
    assert(emptyPop);

    bool emptyPeek = false;
    try {
        stack.peek();
    } catch (const std::out_of_range&) {
        emptyPeek = true;
    }
    assert(emptyPeek);

    stack.push(10);
    assert(!stack.isEmpty() && stack.peek() == 10);
    stack.push(20);
    stack.push(30);
    assert(stack.peek() == 30 && stack.getSize() == 3);

    std::ostringstream output;
    auto* previous = std::cout.rdbuf(output.rdbuf());
    stack.display();
    std::cout.rdbuf(previous);
    assert(output.str() == "30 -> 20 -> 10\n");

    assert(stack.pop() == 30);
    assert(stack.pop() == 20);
    assert(stack.pop() == 10);
    assert(stack.isEmpty() && stack.getSize() == 0);

    for (int i = 0; i < 100; ++i) {
        stack.push(i);
        stack.clear();
        assert(stack.isEmpty() && stack.getSize() == 0);
    }
}
