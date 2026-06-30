#include <iostream>

struct stack {
	size_t capacity = 10;
	size_t top = 0;
	std::string* arr = new std::string[capacity];
};

void push(stack& s, std::string elem) {
	s.arr[++s.top] = elem;
}

std::string pop(stack& s) {
	return s.arr[--s.top];
}

std::string extractTagName(const std::string& str, size_t pos) {
	size_t start = pos + 1;
	size_t end = str.find('>', start);
	if (end == std::string::npos) { return ""; }
	std::string tag = str.substr(start, end - start);
	if (!tag.empty() && tag[0] == '/') {
		tag = tag.substr(1);
	}
	return tag;
}

bool isEmpty(const stack& s) {
	return s.top == 0;
}

bool isValid(const std::string& str, stack& s) {
	size_t pos = 0;
	while (pos < str.size()) {
		if (str[pos] == '<') {
			std::string tagName = extractTagName(str, pos);
			if (tagName.empty()) { return false; }
			if (str[pos + 1] == '/') {
				if (isEmpty(s) || s.arr[s.top] != tagName) {
					return false;
				}
				pop(s);
			}
			else {
				push(s, tagName);
			}
			pos = str.find('>', pos) + 1;
		}
		else {
			pos++;
		}
	}
	return isEmpty(s);
}

int main() {
	std::string str = "<html> <body> </body> </html>";
	stack s;
	std::cout << isValid(str, s);
}