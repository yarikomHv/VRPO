#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <iomanip>

// ==========================================
// 1. Базовый класс "Персона"
// ==========================================
class Person {
protected:
    std::string firstName;
    std::string patronymic;
    std::string lastName;

public:
    Person(const std::string& last, const std::string& first, const std::string& patr)
        : firstName(first), patronymic(patr), lastName(last) {}

    virtual ~Person() = default;

    // Метод ПолучитьФИО()
    std::string getFullName() const {
        return lastName + " " + firstName + " " + patronymic;
    }
};

class Subject {
private:
    std::string name;

public:
    explicit Subject(const std::string& subjectName) : name(subjectName) {}

    std::string getName() const {
        return name;
    }
};

// ==========================================
// 3. Класс "Факультет"
// ==========================================
class Faculty {
private:
    std::string name;
    int enrollmentPlan; // ПланНабора

public:
    Faculty(const std::string& facultyName, int plan)
        : name(facultyName), enrollmentPlan(plan) {}

    std::string getName() const {
        return name;
    }

    // Метод ПолучитьПлан()
    int getPlan() const {
        return enrollmentPlan;
    }
};


// "Балл"

class Score {
private:
    int value;               // Значение
    const Subject* subject;  // Ассоциация "по предмету" (1)

public:
    Score(int val, const Subject* subj) : value(val), subject(subj) {}

    int getValue() const {
        return value;
    }

    const Subject* getSubject() const {
        return subject;
    }
};

// Предварительное объявление класса "Заявка" для использования в "Абитуриенте"
class Application;

// ==========================================
// 5. Класс "Абитуриент" (наследуется от "Персона")
// ==========================================
class Applicant : public Person {
private:
    std::string certificateNumber; // НомерАттестата
    float certificateScore;        // БаллАттестата

public:
    Applicant(const std::string& last, const std::string& first, const std::string& patr,
              const std::string& certNum, float certScore)
        : Person(last, first, patr),
          certificateNumber(certNum),
          certificateScore(certScore) {}

    std::string getCertificateNumber() const {
        return certificateNumber;
    }

    float getCertificateScore() const {
        return certificateScore;
    }

    // Метод ПодатьЗаявку()
    Application submitApplication(const Faculty* faculty, const std::string& date) const;

    // Метод ВвестиБаллы()
    void enterScores(Application& app, const std::vector<Subject>& subjects) const;
};

// ==========================================
// 6. Класс "Заявка"
// ==========================================
class Application {
private:
    std::string date;          // Дата
    float totalScore;          // СуммаБаллов
    bool enrolled;             // Статус зачисления

    const Applicant* applicant; // Ассоциация с Абитуриентом
    const Faculty* faculty;     // Ассоциация "на факультет" (1)
    std::vector<Score> scores;  // Композиция с Баллами (1..*)

public:
    Application(const Applicant* appl, const Faculty* fac, const std::string& appDate)
        : date(appDate), totalScore(0.0f), enrolled(false), applicant(appl), faculty(fac) {}

    void addScore(const Score& score) {
        scores.push_back(score);
    }

    // Метод ПодсчитатьСумму()
    float calculateTotal() {
        float sum = (applicant != nullptr) ? applicant->getCertificateScore() : 0.0f;
        for (const auto& s : scores) {
            sum += s.getValue();
        }
        totalScore = sum;
        return totalScore;
    }

    const Applicant* getApplicant() const { return applicant; }
    const Faculty* getFaculty() const { return faculty; }
    float getTotalScore() const { return totalScore; }
    bool isEnrolled() const { return enrolled; }
    void setEnrolled(bool status) { enrolled = status; }
};

// Реализация методов Абитуриента после определения класса Заявка
Application Applicant::submitApplication(const Faculty* faculty, const std::string& date) const {
    return Application(this, faculty, date);
}

void Applicant::enterScores(Application& app, const std::vector<Subject>& subjects) const {
    std::cout << "Введите баллы по предметам (от 0 до 100):\n";
    for (const auto& subj : subjects) {
        int val = 0;
        std::cout << "  " << subj.getName() << ": ";
        std::cin >> val;
        app.addScore(Score(val, &subj));
    }
}

// ==========================================
// 7. Класс "Ведомость"
// ==========================================
class Statement {
private:
    std::string date;                       // Дата
    std::vector<Application*> applications; // Агрегация с Заявками (0..*)

public:
    explicit Statement(const std::string& statementDate) : date(statementDate) {}

    // Метод ДобавитьЗапись()
    void addRecord(Application* app) {
        applications.push_back(app);
    }

    // Метод Ранжировать() — сортировка заявок по убыванию суммы баллов
    void rank() {
        std::sort(applications.begin(), applications.end(),
                  [](const Application* a, const Application* b) {
                      return a->getTotalScore() > b->getTotalScore();
                  });
    }

    // Метод Зачислить() — определение зачисленных в пределах плана набора
    void enroll() {
        // Счетчик уже зачисленных на каждый факультет
        std::map<const Faculty*, int> enrolledCount;

        for (Application* app : applications) {
            const Faculty* fac = app->getFaculty();
            if (enrolledCount[fac] < fac->getPlan()) {
                app->setEnrolled(true);
                enrolledCount[fac]++;
            } else {
                app->setEnrolled(false);
            }
        }
    }

    // Вывод итоговой ведомости в консоль
    void printResults() const {
        std::cout << "\n================ ВЕДОМОСТЬ от " << date << " ================\n";
        std::cout << std::fixed << std::setprecision(1);

        int num = 1;
        for (const Application* app : applications) {
            std::cout << num++ << ". "
                      << app->getApplicant()->getFullName()
                      << " | Факультет: " << app->getFaculty()->getName()
                      << " | Сумма баллов: " << app->getTotalScore()
                      << " | Статус: " << (app->isEnrolled() ? "ЗАЧИСЛЕН" : "Не зачислен")
                      << "\n";
        }
        std::cout << "===========================================================\n";
    }
};

// ==========================================
// 8. Класс "Администратор" (наследуется от "Персона")
// ==========================================
class Administrator : public Person {
private:
    std::string position; // Должность

public:
    Administrator(const std::string& last, const std::string& first, const std::string& patr,
                  const std::string& pos)
        : Person(last, first, patr), position(pos) {}

    // Метод ВнестиРезультаты()
    void registerResults(Statement& statement, Application* app) const {
        app->calculateTotal();
        statement.addRecord(app);
    }
};

// ==========================================
// Главная функция (консольный интерфейс)
// ==========================================
int main() {

    // 1. Задаем список предметов и факультетов с планом набора
    std::vector<Subject> subjects = {
        Subject("Математика"),
        Subject("Русский язык"),
        Subject("Информатика")
    };

    std::vector<Faculty> faculties = {
        Faculty("Факультет информатики", 2), // план набора: 2 человека
        Faculty("Экономический факультет", 1) // план набора: 1 человек
    };

    // 2. Создаем администратора и ведомость
    Administrator admin("Иванов", "Петр", "Сергеевич", "Секретарь приемной комиссии");
    Statement statement("25.07.2025");

    std::cout << "=== Система «Приемная комиссия» ===\n";
    std::cout << "Администратор: " << admin.getFullName() << "\n\n";

    std::cout << "Доступные факультеты:\n";
    for (size_t i = 0; i < faculties.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << faculties[i].getName()
                  << " (план набора: " << faculties[i].getPlan() << ")\n";
    }

    int count = 0;
    std::cout << "\nВведите количество абитуриентов: ";
    std::cin >> count;

    // Заранее резервируем память, чтобы указатели на элементы векторов не сломались
    std::vector<Applicant> applicants;
    std::vector<Application> applications;
    applicants.reserve(count);
    applications.reserve(count);

    // 3. Регистрация абитуриентов, подача заявок и ввод баллов
    for (int i = 0; i < count; ++i) {
        std::string last, first, patr, certNum;
        float certScore = 0.0f;
        int facChoice = 1;

        std::cout << "\n--- Абитуриент #" << (i + 1) << " ---\n";
        std::cout << "Фамилия Имя Отчество (через пробел): ";
        std::cin >> last >> first >> patr;

        std::cout << "Номер аттестата: ";
        std::cin >> certNum;

        std::cout << "Балл аттестата (например, 4.8): ";
        std::cin >> certScore;

        do {
            std::cout << "Выберите номер факультета (1-" << faculties.size() << "): ";
            std::cin >> facChoice;
        } while (facChoice < 1 || facChoice > static_cast<int>(faculties.size()));

        // Создаем абитуриента
        applicants.emplace_back(last, first, patr, certNum, certScore);
        Applicant& currentApplicant = applicants.back();

        // Абитуриент подает заявку на выбранный факультет и вводит баллы
        applications.push_back(currentApplicant.submitApplication(&faculties[facChoice - 1], "25.07.2025"));
        Application& currentApp = applications.back();
        currentApplicant.enterScores(currentApp, subjects);

        // Администратор регистрирует результаты в ведомости
        admin.registerResults(statement, &currentApp);
    }

    // 4. Подведение итогов: ранжирование и зачисление
    statement.rank();
    statement.enroll();
    statement.printResults();

    return 0;
}