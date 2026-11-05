#pragma once
#include <iostream>
#include <string>

using namespace std;

class TRAIN {
private:
    TRAIN* ptr = nullptr;
    int size = 0;

    string destination;
    string train_number;
    int departure_time_hours = 0;
    int departure_time_minutes = 0;

public:
    TRAIN();
    TRAIN(int x);
    TRAIN(const TRAIN& other);
    ~TRAIN();

    void push();
    void pop(int num);
    void show() const;
    void destination_in_vocabulary();
    void destination_after_time() const;
    void edit(int change);

    friend ostream& operator<<(ostream& out, const TRAIN& obj);
    friend istream& operator>>(istream& in, TRAIN& obj);

    string getDestination() const { return destination; }
    string getTrain_number() const { return train_number; }
    int getDeparture_time_hours() const { return departure_time_hours; }
    int getDeparture_time_minutes() const { return departure_time_minutes; }

    void setDestination(const string& dest) { destination = dest; }
    void setTrain_number(const string& num) { train_number = num; }
    void setDeparture_time_hours(int h) { departure_time_hours = h; }
    void setDeparture_time_minutes(int m) { departure_time_minutes = m; }
};
