// Класс для работы с JSON-файлами.

class ConverterJSON
{
public:
// Конструктор по умолчанию.	
	ConverterJSON()=default;
//	ConverterJSON(){};

// Метод для получения содержимого файла config.json.
// Возвращает список с содержимым в текстовых файлах, перечисленных в поле files в config.json, 
// а также выводит в консоль информацию о названии и версии приложения.
	std::vector<std::string> GetTextDocuments();

// Метод для считывания поля max_responses для определения предельного количества ответов на один запрос.
	int GetResponsesLimit();

// Метод для получения запросов из файла requests.json.
// Возвращает список запросов из файла requests.json.
	std::vector<std::string> GetRequests();

// Метод, записывающий результаты выполнения поисковых запросов в файл answers.json.
void putAnswers(std::vector<std::vector<std::pair<int,float>>>);

private:
// Максимальное количество ответов на один запрос.
	int iMax_responses;
};
