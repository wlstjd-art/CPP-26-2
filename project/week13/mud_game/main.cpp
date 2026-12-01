#include <iostream>
#include <string>
#include <vector>
#include "user.h"
using namespace std;

const int mapX = 5;
const int mapY = 5;

// 사용자 정의 함수
bool checkXY(int user_x, int mapX, int user_y, int mapY);
void displayMap(const vector<vector<int>>& map, int user_x, int user_y, const string& mark);
bool checkGoal(const vector<vector<int>>& map, int user_x, int user_y);
void checkstate(const vector<vector<int>>& map, int user_x, int user_y, User* user);

// 유저 한 명이 게임을 진행하는 함수
// user: User* 포인터 (Magician* / Warrior* 를 상향형 변환해서 받는다)
//       -> user->doAttack()은 virtual이라 실제 객체(마법사/전사)의 공격이 호출된다 (다형성)
// name: 화면에 표시할 이름 / mark: 지도에 표시할 표시
// user_x, user_y: 유저의 위치 (참조로 받아서 이동 후에도 유지)
// 반환값: 0=게임 계속, 1=목적지 도착, -1=사망, -2=종료 명령
int playGame(User* user, const string& name, const string& mark,
	const vector<vector<int>>& map, int& user_x, int& user_y);

// 메인 함수
int main() {

	// ===== 게임 시작 시 직업 선택 =====
	// User는 추상 클래스 -> User 객체는 못 만들고, User* 포인터만 쓸 수 있다
	int job = 0;
	string name = "";
	string mark = "";
	User* user = nullptr;

	while (true) {
		cout << "직업을 선택하세요 (1: Magician, 2: Warrior): ";
		if (!(cin >> job)) { // 숫자 이외의 입력이면 스트림 초기화 후 다시 받기
			cin.clear();
			cin.ignore(10000, '\n');
			cout << "숫자를 입력해 주세요." << endl;
			continue;
		}
		if (job == 1) {
			user = new Magician(); // Magician* -> User* 상향형 변환 (Magician is a User)
			name = "마법사";
			mark = "MAGE";
			break;
		}
		else if (job == 2) {
			user = new Warrior(); // Warrior* -> User* 상향형 변환 (Warrior is a User)
			name = "전사";
			mark = "WARR";
			break;
		}
		else {
			cout << "1 또는 2를 입력해 주세요." << endl;
		}
	}

	cout << name << "(으)로 게임을 시작합니다!" << endl;

	// 0은 빈 공간, 1은 아이템, 2는 적, 3은 포션, 4는 목적지
	vector<vector<int>> map = {
		{0, 1, 2, 0, 4},
		{1, 0, 0, 2, 0},
		{0, 0, 0, 0, 0},
		{0, 2, 3, 0, 0},
		{3, 0, 0, 0, 2}
	};

	// 선택한 유저 한 명의 시작 위치
	int user_x = 0, user_y = 0;

	// ===== 한 명의 유저만 게임 진행 (번갈아가며 진행X) =====
	while (true) {

		int result = playGame(user, name, mark, map, user_x, user_y);

		if (result == 1) { // 목적지 도착
			cout << name << "이(가) 목적지에 도착했습니다! 축하합니다!" << endl;
			cout << "게임을 종료합니다." << endl;
			break;
		}
		else if (result == -1) { // 사망
			cout << "게임을 종료합니다." << endl;
			break;
		}
		else if (result == -2) { // 종료 명령
			break;
		}
	}

	// 힙에 만든 객체 반환 (User 가상 소멸자 -> 자식 소멸자까지 호출된다)
	delete user;
	return 0;
}

// 유저 한 명의 차례를 진행하는 함수 (반환값: 0=계속, 1=목적지, -1=사망, -2=종료)
int playGame(User* user, const string& name, const string& mark,
	const vector<vector<int>>& map, int& user_x, int& user_y) {

	string user_input = "";
	cout << "[" << name << "] 현재 HP: " << user->GetHP() << "   ";
	cout << "명령어를 입력하세요 (상,하,좌,우,지도,정보,종료): ";
	cin >> user_input;

	if (user_input == "상") {
		// 위로 한 칸 올라가기
		user_y -= 1;
		if (checkXY(user_x, mapX, user_y, mapY) == false) {
			cout << "맵을 벗어났습니다. 다시 돌아갑니다." << endl;
			user_y += 1;
		}
		else {
			cout << "한 칸 올라갑니다." << endl;
			displayMap(map, user_x, user_y, mark);
			checkstate(map, user_x, user_y, user);
			user->DecreaseHP(1); // 한 칸 이동할 때마다 HP 1 감소
		}
	}
	else if (user_input == "하") {
		// 아래로 한 칸 내려가기
		user_y += 1;
		if (checkXY(user_x, mapX, user_y, mapY) == false) {
			cout << "맵을 벗어났습니다. 다시 돌아갑니다." << endl;
			user_y -= 1;
		}
		else {
			cout << "한 칸 내려갑니다." << endl;
			displayMap(map, user_x, user_y, mark);
			checkstate(map, user_x, user_y, user);
			user->DecreaseHP(1);
		}
	}
	else if (user_input == "좌") {
		// 왼쪽으로 이동하기
		user_x -= 1;
		if (checkXY(user_x, mapX, user_y, mapY) == false) {
			cout << "맵을 벗어났습니다. 다시 돌아갑니다." << endl;
			user_x += 1;
		}
		else {
			cout << "왼쪽으로 이동합니다." << endl;
			displayMap(map, user_x, user_y, mark);
			checkstate(map, user_x, user_y, user);
			user->DecreaseHP(1);
		}
	}
	else if (user_input == "우") {
		// 오른쪽으로 이동하기
		user_x += 1;
		if (checkXY(user_x, mapX, user_y, mapY) == false) {
			cout << "맵을 벗어났습니다. 다시 돌아갑니다." << endl;
			user_x -= 1;
		}
		else {
			cout << "오른쪽으로 이동합니다." << endl;
			displayMap(map, user_x, user_y, mark);
			checkstate(map, user_x, user_y, user);
			user->DecreaseHP(1);
		}
	}
	else if (user_input == "지도") {
		// 지도 보여주기
		displayMap(map, user_x, user_y, mark);
	}
	else if (user_input == "정보") {
		// 현재 유저 정보 보여주기
		cout << *user << endl;
	}
	else if (user_input == "종료") {
		cout << "종료합니다.";
		return -2;
	}
	else {
		cout << "잘못된 입력입니다. 차례를 넘깁니다." << endl;
		return 0;
	}

	// 목적지에 도달했는지 / 사망했는지 체크
	if (checkGoal(map, user_x, user_y) == true) {
		return 1;
	}
	if (user->CheckUser() == false) {
		cout << name << "의 HP가 0 이하가 되었습니다. 사망했습니다!" << endl;
		return -1;
	}
	return 0;
}

// 지도와 사용자 위치 출력하는 함수 (mark: 유저의 표시 - MAGE/WARR)
void displayMap(const vector<vector<int>>& map, int user_x, int user_y, const string& mark) {
	for (int i = 0; i < mapY; i++) {
		for (int j = 0; j < mapX; j++) {
			if (i == user_y && j == user_x) {
				cout << " " << mark << " |";
			}
			else {
				int posState = map[i][j];
				switch (posState) {
				case 0:
					cout << "      |"; // 6칸 공백
					break;
				case 1:
					cout << "아이템|";
					break;
				case 2:
					cout << "  적  |"; // 양 옆 2칸 공백
					break;
				case 3:
					cout << " 포션 |"; // 양 옆 1칸 공백
					break;
				case 4:
					cout << "목적지|";
					break;
				}
			}
		}
		cout << endl;
		cout << " -------------------------------- " << endl;
	}
}

// 이동하려는 곳이 유효한 좌표인지 체크하는 함수
bool checkXY(int user_x, int mapX, int user_y, int mapY) {
	bool checkFlag = false;
	if (user_x >= 0 && user_x < mapX && user_y >= 0 && user_y < mapY) {
		checkFlag = true;
	}
	return checkFlag;
}

// 유저의 위치가 목적지인지 체크하는 함수
bool checkGoal(const vector<vector<int>>& map, int user_x, int user_y) {
	// 목적지 도착하면
	if (map[user_y][user_x] == 4) {
		return true;
	}
	return false;
}

// 뭔갈 만나나?
void checkstate(const vector<vector<int>>& map, int user_x, int user_y, User* user) {
	// 0은 빈 공간, 1은 아이템, 2는 적, 3은 포션, 4는 목적지

	if (map[user_y][user_x] == 1) {
		cout << "아이템이 있습니다. hp가 1증가합니다!" << endl;
		user->IncreaseHP(1);
		user->IncreaseItemCnt(); // 아이템 횟수 증가
	}
	else if (map[user_y][user_x] == 2) {
		user->doAttack(); // 적을 만나면 공격! (virtual이라 마법사는 "마법 사용", 전사는 "베기 사용"이 출력됨)
		cout << "적을 공격했습니다. 체력이 2가 줄어듭니다!!" << endl;
		user->DecreaseHP(2);
	}
	else if (map[user_y][user_x] == 3) {
		cout << "포션이 있습니다!!!! HP가 2가 증가됩니다!" << endl;
		user->IncreaseHP(2);
	}
	else if (map[user_y][user_x] == 4) {
		// 목적지는 이벤트 없음
	}
	else if (map[user_y][user_x] == 0) {
		cout << "빈칸입니다~~ 빈칸은 늘 HP가 1감소합니다!" << endl;
		user->DecreaseHP(1);
	}
}
