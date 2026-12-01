#include <iostream>
#include <fstream> // 파일 스트림을 위한 헤더

using namespace std;

int main() {
    // 클래스 객체 -> 스트림 객체
    // 파일 입력 스트림 생성 및 초기화
    ifstream is{ "numbers.txt" };

    if (!is) { // operator bool() 변환으로 스트림 생성 여부 확인
        cerr << "파일을 열 수 없습니다!" << endl;
        return 1;
    }

    // 파일에서 데이터 읽기
    int number;
    while (is >> number) 
        cout << number << " "; 

    cout << endl;
    return 0;
}
