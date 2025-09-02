#include <string>
#include <fstream>
#include <iostream>

class File{
std::fstream fs;

	public:
	File(std::string path, bool del)
	{
		try {
		
		if(del)
			fs.open(path, std::ios::in | std::ios::out | std::ios::trunc); 
        else
            fs.open(path, std::ios::in | std::ios::out | std::ios::app);

		if (!fs.is_open()) {
                throw std::runtime_error("Can not open file");
        }
		}

		catch (const std::exception& ex) {
			std::cout << ex.what() << std::endl;
		}

	}

	void output_file() {
        std::string msg;
        std::cin.ignore(); // очистка буфера, чтобы не было проблем после ввода символов
        std::getline(std::cin, msg);
        fs << msg << std::endl;
    }

    void input_file() {
        fs.clear();              // сброс флагов ошибок
        fs.seekg(0);             // перейти в начало файла
        char ch;
        while (fs.get(ch)) {
            std::cout << ch;
        }
        std::cout << std::endl;
    }

	~File(){
		if (fs.is_open())
			fs.close();
	}
};

int main()
{
	std::cout << "Enter file path" << std::endl;
	std::string path;
	std::cin >> path;

	std::cout << "Delete contents of the file y/n";
	bool del;
	{
		char choice;
		std::cin >> choice;
		if(choice == 'y') del = true;
		else del = false;
	}
	std::cout << std::endl;

	File file(path, del);

	std::cout << "Write text - w, Read text - r";
	char choice;
	std::cin >> choice;
	std::cout << std::endl;

	if(choice == 'w') file.output_file();
	else if(choice == 'r') file.input_file();

	return 0;
}
