#include <iostream>
#include <cassert>
#include <functional>

using namespace std;

template <typename Arg1, typename Arg2, typename Result>
class Miles_Walked {
public:
	typedef function<Result(Arg1, Arg2)> Func;

	explicit Miles_Walked(Func f) : func_(f), times_called(0), has_prev(false), last_result(){}

	Result apply(const Arg1& current, const Arg2& walked) {
		Result r = func_(current, walked);
		++times_called;
		last_result = r;
		has_prev = true;
		return r;
	}

	size_t get_count() const { return times_called; }
	bool has_prev_result() const { return has_prev; }
	const Result& get_prev_result() const {
		assert(has_prev && "No Previous Result Yet!");
		return last_result;
	}

private:
	Func func_;
	size_t times_called;
	bool has_prev;
	Result last_result;
};

int main() {

	//Function 1
	auto updateMiles = [](double currentMiles, double newMiles) {
		return currentMiles + newMiles;
	};

	Miles_Walked<double, double, double> trackerA(updateMiles);

	//First Walk
	double total1 = trackerA.apply(0.0, 2.5);
	assert(total1 == 2.5);
	assert(trackerA.get_count() == 1);
	assert(trackerA.has_prev_result());
	assert(trackerA.get_prev_result() == 2.5);

	//Second Walk
	double total2 = trackerA.apply(total1, 1.2);
	assert(total2 == 3.7);
	assert(trackerA.get_count() == 2);
	assert(trackerA.has_prev_result());
	assert(trackerA.get_prev_result() == 3.7);

	//Third Walk
	double total3 = trackerA.apply(total2, 5.0);
	assert(total3 == 8.7);
	assert(trackerA.get_count() == 3);
	assert(trackerA.has_prev_result());
	assert(trackerA.get_prev_result() == 8.7);


	//Second Function
	auto mph_times_hours = [](double mph, double hours) {
		return mph * hours;
	};

	Miles_Walked<double, double, double> trackerB(mph_times_hours);

	//First Trip
	double trip1 = trackerB.apply(3.0, 1.5);
	assert(trip1 == 4.5);
	assert(trackerB.get_count() == 1);
	assert(trackerB.get_prev_result() == 4.5);

	//Second Trip
	double trip2 = trackerB.apply(2.5, 2.0);
	assert(trip2 == 5.0);
	assert(trackerB.get_count() == 2);
	assert(trackerB.get_prev_result() == 5.0);

	//Independence
	assert(trackerA.get_count() == 3);
	assert(trackerB.get_count() == 2);

	cout << "All Tests Passed!\n";
	return 0;
}
