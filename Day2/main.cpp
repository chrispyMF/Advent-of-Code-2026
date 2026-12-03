#include <iostream>
#include <stack>
#include <map>
#include <fstream>

static void reverseStack(std::stack<char> &st) {
    std::stack<char> temp;
    while (!st.empty()) {
        temp.push(st.top());
        st.pop();
    }
    st = temp;
}
static void setColorStack(std::stack<char> &st) {
    std::string pattern = "roygbv";
    int repeats = 500; // Repeats the pattern 3 times (18 chars total)

    std::stack<char> colorStack;

    for (int i = 0; i < repeats; ++i) {
        // Iterate backwards so 'r' ends up on top
        for (auto it = pattern.rbegin(); it != pattern.rend(); ++it) {
            colorStack.push(*it);
        }
    }
    st = colorStack;
}
static void popNumber(std::stack<char> &st, int numPops) {
    for (int i = 0; i < numPops; ++i) {
        st.pop();
    }
}

int main() {
    std::stack<char> st;
    std::stack<char> colorStack;
    std::map<char,int> charMap = {(r,1), (o,2), (y,3), (g,4), (b,5), (v,6)};
    std::fstream file("input.txt");
    char c;

    while (file >> c) {
        st.push(c);
    }
    reverseStack(st);
    setColorStack(colorStack);

    int mvCount = 0;
    while (!st.empty()) {
        if (st.top() == colorStack.top()) {
            mvCount++;
            st.pop();
            popNumber(colorStack, 6);
        }
        else {

        }
    }

    std::cout << st.top() << std::endl;
    return 0;
}

