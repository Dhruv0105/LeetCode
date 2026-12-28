class MyCalendarTwo {
private:
    vector<pair<int, int>> booked;
    vector<pair<int, int>> overlaps;
public:
    MyCalendarTwo() {
    }
    bool book(int startTime, int endTime) {
        for (auto &event : overlaps) {
            int start = max(startTime, event.first);
            int end = min(endTime, event.second);
            if (start < end) {
                return false;
            }
        }
        for (auto &event : booked) {
            int start = max(startTime, event.first);
            int end = min(endTime, event.second);
            if (start < end) {
                overlaps.push_back({start, end});
            }
        }
        booked.push_back({startTime, endTime});
        return true;
    }
};
