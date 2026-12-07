#include <iostream>
using namespace std;

int main()
{
    auto average = [](int mid, int final) {
        return (mid + final) / 2.0;
    };

    auto is_pass = [](double score) {
        return score >= 60;
    };

    int mid, final;
    cout << "중간고사와 기말고사 점수 입력: ";
    cin >> mid >> final;

    double score = average(mid, final);
    cout << "평균 점수: " << score << endl;
    if (is_pass(score))
        cout << "합격" << endl;
    else
        cout << "불합격" << endl;

    return 0;
}
