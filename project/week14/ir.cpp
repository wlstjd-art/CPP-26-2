#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

// ===== 1. Document 클래스 정의하기 =====
// 파일을 읽어서 하나의 Document 객체로 저장해놓기!
class Document {
	string fileName; // 예: doc1.txt
	string text; // 파일 전체 내용 (공백/줄바꿈 포함 원문)

public:
	Document() : fileName(""), text("") {}
	Document(const string& fileName, const string& text) : fileName(fileName), text(text) {}

	string GetFileName() const { return fileName; }
	string GetText() const { return text; }
};

// ===== 2. readFile() : 파일 읽기 =====
// 파일 전체 내용을 한 문자열로 읽어온다. 실패하면 runtime_error를 던진다.
string readFile(const string& path) {
	ifstream is{ path }; // 파일 입력 스트림 생성 및 초기화
	if (!is) {
		throw runtime_error(path + " 파일을 열 수 없습니다.");
	}
	string content;
	string line;
	while (getline(is, line)) { // 한 줄씩 읽어서 붙인다 (공백 기준과 무관하게 전체 내용 확보)
		if (!content.empty()) content += " ";
		content += line;
	}
	return content;
}

// ===== 3. Tokenization : 문장을 단어로 나누기 =====
// 긴 문자열을 검색에 사용할 작은 단위인 token들의 vector<string>으로 바꾸기
// - 단어: 영문/숫자로 이어진 덩어리 (C++ -> c++, doc1.txt -> doc1, txt)
// - 대소문자 전처리 옵션(toLower)에 따라 소문자화하거나 원형 그대로 둔다
vector<string> tokenize(const string& text, bool toLower) {
	vector<string> tokens;
	string current;

	auto flush = [&]() {
		if (!current.empty()) {
			tokens.push_back(current);
			current.clear();
		}
	};

	for (char c : text) {
		if (isalnum(static_cast<unsigned char>(c))) { // 영문/숫자는 단어의 일부
			current += static_cast<char>(tolower(static_cast<unsigned char>(c)));
		}
		else { // 그 외 문자(공백, 구두점)는 구분자
			flush();
		}
	}
	flush();

	if (!toLower) { // 소문자화 전처리를 쓰지 않으면 원문의 대/소문자 형태를 복원한다
		for (size_t i = 0; i < tokens.size(); i++) {
			size_t pos = text.find(tokens[i]); // 단순 검색: 원문에서 같은 글자열 위치 찾기
			if (pos == string::npos) {
				// tolower로 바뀐 형태가 원문에 없는 경우(예: 대문자 섞임)는 소문자 그대로 사용
				continue;
			}
			tokens[i] = text.substr(pos, tokens[i].size());
		}
	}

	return tokens;
}

// ===== 4. Vocabulary 만들기 (벡터의 좌표축 정하기) =====
// 모든 문서에서 등장한 단어를 중복없이 모은 목록 (첫 등장 순서 유지)
vector<string> buildVocabulary(const vector<vector<string>>& docTokens) {
	vector<string> vocabulary;
	set<string> seen;
	for (const auto& tokens : docTokens) {
		for (const string& token : tokens) {
			if (!seen.count(token)) {
				seen.insert(token);
				vocabulary.push_back(token);
			}
		}
	}
	return vocabulary;
}

// ===== 5. 문서를 벡터로 만들기 =====
// 표현 방식: 1=TF(Count-vector), 2=Binary, 3=Smoothing TF, 4=TF-IDF
vector<double> textToVector(const vector<string>& tokens, const vector<string>& vocabulary,
	int representation, double totalDocs, const map<string, int>& docFreq) {

	vector<double> counts(vocabulary.size(), 0.0);
	for (const string& token : tokens) {
		for (size_t i = 0; i < vocabulary.size(); i++) {
			if (vocabulary[i] == token) { // vocabulary의 각 위치에 해당 단어 등장 횟수 기록
				counts[i] += 1.0;
				break;
			}
		}
	}

	vector<double> vec(vocabulary.size(), 0.0);
	double totalWords = static_cast<double>(tokens.size()); // 문서내 총 단어수

	for (size_t i = 0; i < vocabulary.size(); i++) {
		double tf = counts[i]; // 그냥 빈도
		switch (representation) {
		case 1: // Simple Term Frequency Vector (Count-vector): 그냥 출현 횟수
			vec[i] = tf;
			break;
		case 2: // Binary Vector: 있냐 1, 없냐 0
			vec[i] = (tf > 0) ? 1.0 : 0.0;
			break;
		case 3: // Smoothing TF Vector: (빈도 + 1) / (총 단어수 + vocabulary 크기)
			vec[i] = (tf + 1.0) / (totalWords + static_cast<double>(vocabulary.size()));
			break;
		case 4: { // TF-IDF Vector: TF x IDF
			double tfNorm = (totalWords > 0) ? (tf / totalWords) : 0.0; // 문서내 특정 단어 출현 횟수 / 총 단어수
			int df = docFreq.count(vocabulary[i]) ? docFreq.at(vocabulary[i]) : 0;
			double idf = log10(totalDocs / static_cast<double>(df)); // Log(총 문서 개수 / 특정 단어가 출현한 문서 개수)
			vec[i] = tfNorm * idf;
			break;
		}
		default:
			throw runtime_error("알 수 없는 벡터 표현 방식입니다.");
		}
	}

	return vec;
}

// ===== 6. 유사도 계산하기 : Cosine Similarity =====
double cosineSimilarity(const vector<double>& a, const vector<double>& b) {
	double dot = 0.0, normA = 0.0, normB = 0.0;
	for (size_t i = 0; i < a.size(); i++) {
		dot += a[i] * b[i]; // Σ (a_i * b_i)
		normA += a[i] * a[i];
		normB += b[i] * b[i];
	}
	if (normA == 0.0 || normB == 0.0) {
		return 0.0; // 한쪽이 전부 0이면 방향이 없다 -> 유사도 0
	}
	return dot / (sqrt(normA) * sqrt(normB));
}

// ===== 사용자 선택 입력 =====
int askChoice(const string& question, const vector<string>& options) {
	while (true) {
		cout << question << endl;
		for (size_t i = 0; i < options.size(); i++) {
			cout << "  " << (i + 1) << ". " << options[i] << endl;
		}
		int choice = 0;
		if (!(cin >> choice)) { // 숫자 이외의 입력
			cin.clear();
			cin.ignore(10000, '\n');
			cout << "숫자를 입력해 주세요." << endl;
			continue;
		}
		if (choice >= 1 && choice <= static_cast<int>(options.size())) {
			return choice;
		}
		cout << "범위를 다시 확인해 주세요." << endl;
	}
}

// ===== 7. 실행결과 : main =====
// 문서객체생성 -> Vocabulary 생성 -> TF Vector 변환 -> 질의입력/변환 -> 유사도 계산 후 순위화
int main() {
	const vector<string> docPaths = { "doc1.txt", "doc2.txt", "doc3.txt", "doc4.txt" };

	// 0. 사용자에게 전처리(소문자화)와 벡터 표현 방식 묻기 (추가할 것 1, 2)
	int lowerChoice = askChoice("전처리 방식을 선택하세요:", { "원본 대/소문자 유지", "문자열 전체 소문자화" });
	bool toLower = (lowerChoice == 2);

	int repChoice = askChoice("Vector 표현 방식을 선택하세요:",
	{ "TF Vector (Count-vector)", "Binary Vector (있냐 1, 없냐 0)", "Smoothing TF Vector", "TF-IDF Vector" });

	vector<Document> documents; // 문서 객체 생성
	try {
		for (const string& path : docPaths) {
			documents.push_back(Document(path, readFile(path)));
		}
	}
	catch (const runtime_error& e) { // 파일을 못 읽으면 검색을 진행할 수 없다
		cerr << "문서 로딩 실패: " << e.what() << endl;
		return 1;
	}

	// 문서 토큰화 -> Vocabulary 생성
	vector<vector<string>> docTokens;
	for (const Document& doc : documents) {
		docTokens.push_back(tokenize(doc.GetText(), toLower));
	}
	vector<string> vocabulary = buildVocabulary(docTokens);

	if (vocabulary.empty()) {
		cerr << "Vocabulary가 비어 있습니다. 문서 내용을 확인해 주세요." << endl;
		return 1;
	}

	// TF-IDF에서 쓰는 문서 빈도(df): 각 단어가 몇 개 문서에 등장했는지
	map<string, int> docFreq;
	for (const auto& tokens : docTokens) {
		set<string> uniqueTokens(tokens.begin(), tokens.end());
		for (const string& token : uniqueTokens) {
			docFreq[token]++;
		}
	}
	double totalDocs = static_cast<double>(documents.size());

	// 문서 벡터 변환
	vector<vector<double>> docVectors;
	for (const auto& tokens : docTokens) {
		docVectors.push_back(textToVector(tokens, vocabulary, repChoice, totalDocs, docFreq));
	}

	// 질의 입력
	string queryLine;
	cout << "\nQuery: ";
	getline(cin >> ws, queryLine); // 앞의 공백/줄바꿈 버리고 한 줄 전체 받기
	vector<string> queryTokens = tokenize(queryLine, toLower);
	if (queryTokens.empty()) {
		cerr << "검색어를 입력하지 않았습니다." << endl;
		return 1;
	}

	// 질의 벡터 변환 (문서와 같은 vocabulary / 같은 표현 방식 사용)
	vector<double> queryVector = textToVector(queryTokens, vocabulary, repChoice, totalDocs, docFreq);

	// 유사도 계산 후 순위화
	vector<pair<double, int>> results; // (유사도, 문서 번호)
	for (size_t i = 0; i < documents.size(); i++) {
		results.push_back({ cosineSimilarity(queryVector, docVectors[i]), static_cast<int>(i) });
	}
	sort(results.begin(), results.end(), [](const pair<double, int>& a, const pair<double, int>& b) {
		if (a.first != b.first) return a.first > b.first; // 유사도 내림차순
		return a.second < b.second; // 같으면 문서 이름 순서로 안정 정렬
	});

	cout << fixed << setprecision(3);
	cout << "\n[Search Results]\n";
	for (size_t rank = 0; rank < results.size(); rank++) {
		const auto& [score, idx] = results[rank];
		cout << (rank + 1) << ". " << documents[idx].GetFileName()
			<< "   similarity: " << score << "\n";
	}

	if (results.empty() || results[0].first == 0.0) {
		cout << "\nBest Match: 없음 (공통 단어 없음)\n";
	}
	else {
		cout << "\nBest Match: " << documents[results[0].second].GetFileName() << "\n";
	}

	return 0;
}
