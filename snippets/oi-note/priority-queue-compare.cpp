struct compare {
    bool operator()(int a, int b) { return a > b; }  // 这里定义了小根堆
};
priority_queue<int, vector<int>, compare> q_min;
