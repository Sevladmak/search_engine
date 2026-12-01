// Структура ответа на запрос: номер документа, относительная релевантность.
struct RelativeIndex
{
	size_t doc_id; // Идентификатор документа (номер элемента в векторе docs), в котором хранится текст.
	float rank; // Относительная релевантность.
	
	bool operator==(const RelativeIndex& other) const
	{
		return (doc_id==other.doc_id && rank==other.rank);
	}
};

// Класс SearchServer для определения релевантности документов поисковым запросам.
class SearchServer
{
public:
// Конструктор класса. 
// Входные параметры: ссылка на экземпляр класса InvertedIndex, 
// по которому выявляется частота слов, встречаемых в запросе, максимальное число ответов на запрос.
	SearchServer(InvertedIndex&, int);

// Метод для обработки поисковых запросов.
// Входные параметры: список поисковых запросов взятых из файла requests.json.
// Возвращает отсортированный список релевантных ответов для заданных запросов.
	std::vector<std::vector<RelativeIndex>> search(const std::vector<std::string>&);
	
private:
// Внутренний экземпляр класса InvertedIndex.
	InvertedIndex _index;

// Максимальное количество ответов на один запрос.
	int iMax_responses;
};