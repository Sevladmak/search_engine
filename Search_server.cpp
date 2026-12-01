// Реализация методов класса SearchServer для определения релевантности документов поисковым запросам.

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <cmath>
#include <algorithm>

#include "Parametres.h"
#include "Inverted_index.h"
#include "Search_server.h"

using namespace std;

// Конструктор класса SearchServer.
// Входные параметры: ссылка на экземпляр класса InvertedIndex, 
// по которому выявляется частота слов, встречаемых в запросе, максимальное число ответов на запрос.
SearchServer::SearchServer(InvertedIndex& idx, int inputMax_responses)
{ 
	_index = idx;
	iMax_responses = inputMax_responses;
}

// Метод для обработки поисковых запросов.
// Входные параметры: список поисковых запросов, взятых из файла requests.json.
// Возвращает отсортированный список релевантных ответов для заданных запросов.
std::vector<std::vector<RelativeIndex>> SearchServer::search(const std::vector<std::string>& queries_input)
{
	// Результат выполнения метода - отсортированный вектор релевантных ответов для запросов.	
	std::vector<std::vector<RelativeIndex>> vecAllRes;
	vecAllRes.clear();
	
	// Список релевантных ответов для конкретного запроса.
	std::vector<RelativeIndex> vecAnswers;
	vecAnswers.clear();

	// Экземпляр структуры RelativeIndex.
	RelativeIndex stRI;

	// Словарь для извлечения слов из конкретного запроса.
	// Ключ - слово, значение - вектор из экземпляров структуры Entry.
	std::map<std::string, std::vector<Entry>> mreqWords;
	// Итератор для взаимодействия со словарем слов из документа.
	std::map<std::string, std::vector<Entry>>::iterator itreq;

	// Итератор для взаимодействия с вектором из экземпляров структуры Entry.
	std::vector<Entry>::iterator itent;

	// Словарь для получения списка релевантных документов, подходящих конкретному запросу.
	// Ключ - номер документа, значение - число, показывающее сколько раз встречаются все
	// слова из запроса в данном документе (абсолютная релевантность).
	std::map<size_t, size_t> mdocList;
	mdocList.clear();
	
	// Итератор для взаимодействия со словарем-списком релевантных документов, подходящих конкретному запросу.
	std::map<size_t, size_t>::iterator itdocList;

	// Поток для извлечения слов из строки запроса.
	std::stringstream ss;

	int iSize = queries_input.size(); // Размер вектора с содержимым запросов.
	int iAbsRelevance = 0; // Абсолютная релевантность.

	std::string strReq = ""; // Содержимое запроса.
	std::string strWord = ""; // Слово, полученное из запроса.

	// Смотрим размер вектора с содержимым запросов. 

	// Если вектор пустой, то выводим сообщение для пользователя об этом, после чего выполнение заканчивается, 
	// возвращается пустой вектор релевантных ответов.	
	if (!iSize)
	{
		std::cout << "List of queries is empty." << endl;			
		return vecAllRes;
	}

	// Если размер вектора с содержимым запросов превышает MAX_NUM_REQUESTS, 
	// то выводим сообщение для пользователя об этом, после чего выполнение продолжается.
	if (iSize > MAX_NUM_REQUESTS)
	{
		std::cout << "The size of queries list is more than MAX_NUM_REQUESTS "<< MAX_NUM_REQUESTS << endl;			
	}

	// Поочередно обрабатываем запросы, находящиеся в queries_input.
	
	for (int i = 0; i < iSize; i++)
	{		
		// Выявляем все слова, встречающиеся в запросе, формируем список уникальных слов и определяем, 
		// в каких документах InvertedIndex они имеются.
			
		// Создаем поток для извлечения слов из строки запроса.
		strReq = queries_input[i];
		ss = std::stringstream(strReq);

		// Извлекаем слова из запроса и для каждого слова высняем, в каких документах базы _index оно встречалось.
		// Если слово уже встречалось в запросе, то ничего не делаем.
		while (ss >> strWord)
		{
			itreq = mreqWords.find(strWord);
			
			if (itreq == mreqWords.end())
			{
				// Слово считывается первый раз в запросе.
				// Добавляем его в mreqWords и в качестве значения для него записываем вектор из структур Entry,
				mreqWords[strWord] = _index.GetWordCount(strWord);
			}
		}

		// Смотрим размер mreqWords. Если его размер превышает MAX_NUM_REQWORDS, или он пустой, 
		// то выводим сообщение для пользователя об этом, после чего выполнение продолжается.

		int iSize = mreqWords.size();
				
		if (!iSize)		
		{
			std::cout << "The query "<< i << " is empty."<< endl;
			continue;			
		}
		if (iSize > MAX_NUM_REQWORDS)		
		{
			std::cout << "The size of query "<< i << " is more than MAX_NUM_REQWORDS "<< MAX_NUM_REQWORDS << endl;			
		}

		// Формируем список релевантных документов, подходящих данному запросу.
		// По ходу дела определяем абсолютную релевантность каждого документа в этом списке.
		
		for(itreq = mreqWords.begin(); itreq != mreqWords.end(); itreq++)
		{
			// Перебираем значения, соответствующее этому итератору (вектор из экземпляров структуры Entry).
			// Добавляем их в список релевантных документов, подходящих запросу с номером i.			
			for(itent = itreq->second.begin(); itent != itreq->second.end(); itent++)
			{
				itdocList = mdocList.find(itent->doc_id);

				if (itdocList == mdocList.end())
				{
					// Такого номера документа еще нет в списке релевантных документов, 
					// добавляем его и в значении для этого слова из запроса указываем номер документа и число, 
					// показывающее сколько раз оно встретилось в документе с таким номером.

					mdocList.emplace(itent->doc_id, itent->count);
					//mdocList.emplace(std::pair<size_t, size_t>(itent->doc_id, itent->count));
				}
				else
				{
					// Такой номер документа уже имеется в списке релевантных документов,
					// в значении для этого номера документа увеличиваем число, 
					// показывающее сколько раз слова из запроса нашлись в этом документе.
					itdocList->second += itent->count;
				}
			}
		}
		
		// Копируем полученный список релевантных документов, подходящих данному запросу, в вектор vecAnswers.
		
		for(itdocList = mdocList.begin(); itdocList != mdocList.end(); itdocList++) 
		{
			stRI.doc_id = itdocList->first;
			stRI.rank = static_cast<float>(itdocList->second);

			vecAnswers.push_back(stRI);
		}

		// Сортируем полученный список релевантных документов, подходящих данному запросу, 
		// по абсолютной релевантности в порядке убывания. В качестве компаратора ставим лямбда-функцию сравнения.
		std::sort(vecAnswers.begin(), vecAnswers.end(), [](const RelativeIndex& stAnswers1, const RelativeIndex& stAnswers2)
		{ return (static_cast<size_t>(stAnswers1.rank) > static_cast<size_t>(stAnswers2.rank)); });

		// Определяем максимальную абсолютную релевантность. Она содержится в первом элементе vecAnswers.
		if (!vecAnswers.empty())
		{
			iAbsRelevance = static_cast<int>(vecAnswers[0].rank);
		}

		// Если размер списка превышает iMax_responses, обрезаем список.

		int iSizeAnswers = vecAnswers.size();
		if (iSizeAnswers >= iMax_responses)
		{
			// Итератор для взаимодействия с вектором из экземпляров структуры RelativeIndex.
			// std::vector<RelativeIndex>::iterator itans = vecAnswers.begin();
			
			// Удаляем лишние элементы начиная с элемента, на который указывает itans и до конца вектора.
			vecAnswers.erase(std::next(vecAnswers.begin(), iMax_responses), vecAnswers.end());
			// vecAnswers.erase((vecAnswers.begin() + iMax_responses), vecAnswers.end());
			
			// Повторно определяем размер измененного вектора vecAnswers.
			iSizeAnswers = vecAnswers.size();
		}		

		// Вычисляем относительную релевантность для всех документов в списке vecAnswers.
		if (iAbsRelevance)
		{
			for(int j = 0; j < iSizeAnswers; j++)
			{			
				vecAnswers[j].rank /=  static_cast<float>(iAbsRelevance);				
			}
		}
	
		// добавляем результат обработки запроса в итоговый вектор vecAllRes.
		vecAllRes.push_back(vecAnswers);
		
		// Очищаем вспомогательные объекты для обработки следующего запроса.
		mreqWords.clear();
		mdocList.clear();
		vecAnswers.clear();
		iAbsRelevance = 0;
	}

	// Выводим сообщение для пользователя о том, что поисковые запросы обработаны.
	std::cout << "Search queries have been processed." << endl;	

	return vecAllRes;
}
