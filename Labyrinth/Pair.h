#ifndef PAIR
#define PAIR

template <class T, class U>
class Pair {
public:
    T key;
    U value;
    Pair(T k, U v) {
        key = k;
        value = v;
    }
    Pair() {

    }
};

#endif