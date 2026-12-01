#include <iostream>
#include <fstream> // 파일 스트림을 위한 헤더

using namespace std;

int main() {

    ofstream os{ "numbers.txt" };

    if (!os) { 
        cerr << "파일을 열 수 없습니다!" << endl;
        exit (1);
    }

  
    for (int i = 0; i < 100; i++)
        os << i << " "; // 0부터 99까지 파일에 저장

    return 0;
}
