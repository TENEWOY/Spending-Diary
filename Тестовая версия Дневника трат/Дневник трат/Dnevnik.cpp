#include "Dnevnik.h"
#include <iostream>

void Diary::addEndum(const string& name, const auto& purchase_amount) {
    static std::mutex fileMutex;
    std::lock_guard<mutex> lock(fileMutex);
    expenses.emplace(name, purchase_amount);
    std::cout << "Запись добавлена в память!\n";
    
    // Открываем файл для дозаписи (append mode)
    std::ofstream outFile("expenses.txt", ios::app);
    outFile.imbue(std::locale("Russian_Russia.1251"));
    if (!outFile.is_open()) {
        std::cerr << "Ошибка открытия файла для записи!\n";
        return;
    }
    if (!std::isfinite(purchase_amount)) {
        std::cerr << "Некорректная сумма покупки!\n";
        return;
    }
    if (name.empty()) {
        std::cerr << "Название категории не может быть пустым!\n";
        return;
	}
    // Записываем данные в файл
    outFile << name << "-" << purchase_amount << "\n";
    outFile.close();

    cout << "Запись сохранена в файл!\n";
}

void Diary::showList() {
    if (expenses.empty()) {
        std::cout << "Дневник пуст!\n";
        return;
    }

    for (const auto& pair : expenses) {
        std::cout << pair.first << ": " << pair.second << " руб.\n";
    }
}

void Diary::findList() {
    for_each(expenses.begin(), expenses.end(), [](const auto& pair) {
        std::cout << pair.first << ": " << pair.second << "\n";
        });
}

void Diary::Deleting_items(const string& category) {
    auto it = expenses.find(category);

    if (it != expenses.end()) {
        expenses.erase(it);
        std::cout << "Категория \"" << category << "\" удалена.\n";
    }
    else {
        std::cout << "Категория \"" << category << "\" не найдена.\n";
    }

	std::cout << "Текущий список расходов:\n";
    
        for (const auto& pair : expenses) {
        std::cout << pair.first << ": " << pair.second << " руб.\n";
    }
}

void Diary::loadFromFile(const string& filename) {
    
        std::ifstream file(filename);
      
        if (file.is_open() ) {
                std::cout << "Файл открыт для чтения!" << std::endl;
            }
            else {
                std::cout << "Файл не открыт, проверьте пожалуйста , правильно ли ввели название !" << std::endl;
            }
            
            file.imbue(std::locale("Russian_Russia.1251"));
				// Проверяем, что файл успешно открыт)
        
        
        
        //if (!file.is_open()) {
              //  throw runtime_error("Ошибка открытия файла " + filename);
          //  }
          //  else {
            //    std::cout << "Файл успешно открыт!" << std::endl;
            //}
     
       /*string line;
        while (getline(file, line)) {
            // Пропускаем пустые строки
            if (line.empty()) continue;

            size_t delimiterPos = line.find(':');
            if (delimiterPos == string::npos) {
               throw runtime_error("Некорректный формат строки: отсутствует разделитель ':'");
           }

            string category = line.substr(0, delimiterPos);
            string amountStr = line.substr(delimiterPos + 1);

            // Удаляем возможные пробелы вокруг значений
            category.erase(remove_if(category.begin(), category.end(), ::isspace), category.end());
            amountStr.erase(remove_if(amountStr.begin(), amountStr.end(), ::isspace), amountStr.end());

            if (category.empty() || amountStr.empty()) {
                throw runtime_error("Некорректный формат строки: пустое значение");
            }

            try {
                double amount = stod(amountStr);
                expenses[category] = amount;
            }
            catch (const invalid_argument&) {
                throw runtime_error("Некорректный формат суммы: " + amountStr);
            }
            catch (const out_of_range&) {
                throw runtime_error("Сумма слишком большая: " + amountStr);
            }
        }
    }
    catch (const exception& e) {
        std::cerr << "Ошибка при загрузке файла: " << e.what() << endl;
    }*/
}

void Diary::showTopExpenses(const map<string, double>& expenses) {
    vector<pair<string, double>> sorted(expenses.begin(), expenses.end());

    sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
        });

    std::cout << "Топ расходов:\n";
    for (const auto& [cat, sum] : sorted) {
        std::cout << cat << ": " << sum << " руб.\n";
    }
}

void Diary::Help() {
    std::cout << "Добро пожаловать в дневник трат \n";
    std::cout << "Ниже описано меню и выбор функций\n";
    std::cout << endl;
    std::cout << "######################################\n";
    std::cout << "Краткая инструкция :\n";
    std::cout << "Для добавления записи нужно ввести название категории и сумму трат\n";
    std::cout << "Ввод осуществляется кнопкой ENTER после ввода названия и суммы\n";
    std::cout << "Вводите число без у.е\n";
    std::cout << "Название файла для открытия 'expenses.txt' \n";
    std::cout << "При желании название файла можно изменить, но тогда нужно будет изменить и в коде\n";
    std::cout << "При повторном открытии файла, данные будут добавляться к уже существующим\n";
    std::cout << "######################################\n";
}

void Diary::Menu() {
    Diary diary;
    int choice;
    
    do {
        std::cout << "\nМеню:\n";
        std::cout << "1. Добавить запись\n";
        std::cout << "2. Показать все записи\n";
        std::cout << "3. Удалить запись\n";
        std::cout << "4. Загрузить из файла\n";
        std::cout << "5. Показать топ расходов\n";
        std::cout << "6. Добавить запись с сегодняшней датой\n";
        std::cout << "0. Выход\n";
        std::cout << "Выберите: ";
        std::cin >> choice;

        if (choice < 0 || choice > 6) {
            std::cout << "Неверный выбор! Пожалуйста, выберите от 0 до 6.\n";
            continue;
		}
        if (calloc == nullptr) {
            std::cerr << "Ошибка выделения памяти!\n";
            return;
		}
       
        switch (choice) {
        case 1: {
            string name;
            double amount;
            std::cout << "Название: "; std::cin.ignore(); // Очистка буфера, если до этого был cin >>
            std::getline(std::cin, name);
            std::cout << "Сумма: "; cin >> amount;
            diary.addEndum(name, amount);
            break;
        }
        case 2:
            diary.showList();
            break;
        case 3: {
            string name;
            std::cout << "Название категории для удаления: ";
            std::cin >> name;
            diary.Deleting_items(name);
            break;
        }
        case 4: {
            string filename;
            std::cout << "Имя файла: ";
            std::cin >> filename;
            diary.loadFromFile(filename);
            //std::cout << "Файл успешно открыт!" << std::endl;
            break;
        }
        case 5: {
            diary.showTopExpenses(diary.expenses);
            break;
        }
        case 6: {
            string name;
            double amount;
            std::cout << "Название: "; std::cin.ignore(); // Очистка буфера, если до этого был cin >>
            std::getline(std::cin, name);
            std::cout << "Сумма: "; std::cin >> amount;
            diary.addEndum(name, amount);
            Date date;
            date.addExpense(name, amount);
            std::cout << "Дата добавлена: " << date.getCurrentDate() << std::endl;
            break;
        }
        case 0:
            std::cout << "Выход...\n";
            std::cout << "Спасибо за использование дневника трат, возвращайтесь!\n";
            break;
        default:
            std::cout << "Неверный выбор!\n";
        }

    } while (choice != 0);
}

void Date::addExpense(const std::string& name, double amount) {
    expenses[name] = { amount, getCurrentDate() };
    std::cout << "Запись добавлена: " << name << ", " << amount << ", " << expenses[name].date << "\n";
}

void Date::Langugage(const std::string& lang) {
    if (lang == "Russian") {
        SetConsoleCP(1251);
        SetConsoleOutputCP(1251);
    }
    else if (lang == "English") {
        SetConsoleCP(437);
        SetConsoleOutputCP(437);
    }
    else {
        std::cout << "Неизвестный язык: " << lang << "\n";
    }
}