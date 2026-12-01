#include <iostream>
#include <string>
#include <sstream>
#include <thread>
#include <mutex>
#include <vector>
#include <map>

#include "Parametres.h"
#include "Inverted_index.h"

using namespace std;

// Мьютексы для блокировки обращения к частотному словарю, вывода сообщения в консоль.
mutex mtxFreqDict, mtxInfo;

// Метод для проведения индексации определенного документа.
// Входные параметры: номер документа, содержимое документа.
void InvertedIndex::indexing(int i, string* ptrstrdoc)
{
	// Словарь для извлечения слов из конкретного документа.
	// Ключ - слово, значение - число,показывающее сколько раз данное слово встречается в этом документе.
	std::map<std::string, int> mdocWords;
	mdocWords.clear();
	
	// Итератор для взаимодействия с частотным словарем.
	std::map<std::string, std::vector<Entry>>::iterator itfreq;

	// Итератор для взаимодействия со словарем слов из документа.
	std::map<std::string, int>::iterator itdoc;
	
	// Вектор экземпляров структуры Entry для добавления значений элементов в частотный словарь.
	std::vector<Entry> vecdocEntryAdd;
	vecdocEntryAdd.clear();
	
	std::string strdoc = *ptrstrdoc; // Содержимое документа.
	std::string strWord = ""; // Слово, полученное из документа.

	// Структура для записи в частотный словарь информации о том, 
	// в каких документах и сколько раз встречается некоторое слово.
	Entry docEntry;
	
	int iSize = 0; // Размер словаря.
		
	// Создаем поток для извлечения слов из строки.
	std::stringstream ss(strdoc);

	// Извлекаем слова из документа и для каждого слова фиксируем сколько раз оно встретилось в этом документе.
	while (ss >> strWord)
	{
		// Смотрим размер считанного слова. Если он превышает MAX_WORD_LENGTH, 
		// то выводим сообщение для пользователя об этом, после чего выполнение продолжается.
		if (strWord.length() > MAX_WORD_LENGTH)
		{
			// На время вывода сообщения в консоль ставим блокировку.
			mtxInfo.lock();			
			std::cout << "The length of word "" << strWord << "" in document "<< i << " more than MAX_WORD_LENGTH "<< MAX_WORD_LENGTH << endl;			
			// Снимаем блокировку.
			mtxInfo.unlock();
		}

		itdoc = mdocWords.find(strWord);
		if (itdoc == mdocWords.end())
		{
			// Слово считывается первый раз в документе.
			// Добавляем его в mdocWords.
			mdocWords[strWord] = 1;
		}
		else
		{
			// Слово уже встречалось в документе.
			// Увеличиваем число, показывающее сколько раз данное слово встречается в документе, на единицу. 
			++(itdoc->second);
		}
	}

	// Смотрим размер mdocWords.
	iSize = mdocWords.size();

	// Если в mdocWords нет никаких слов, то выводим сообщение для пользователя об этом, после чего выполнение заканчивается.
	
	if (!iSize)
	{
		// На время вывода сообщения в консоль ставим блокировку.
		mtxInfo.lock();		
		std::cout << "The document "<< i <<" is empty." << endl;			
		// Снимаем блокировку.
		mtxInfo.unlock();
		return;
	}

	// Если размер mdocWords превышает MAX_NUM_DOCWORDS, то выводим сообщение для пользователя об этом,
	// после чего выполнение продолжается.

	if (iSize > MAX_NUM_DOCWORDS)
	{
		// На время вывода сообщения в консоль ставим блокировку.
		mtxInfo.lock();			
		std::cout << "The number of words in document "<< i <<" more than MAX_NUM_DOCWORDS "<< MAX_NUM_DOCWORDS << endl;			
		// Снимаем блокировку.
		mtxInfo.unlock();
	}
		
	// После обработки документа добавляем все слова, найденные в нём, в частотный словарь.
	// Если в частотном словаре уже есть какое-либо слово (ключ), то дополняем значение для него  
	// записью в виде структуры Entry о том, что оно столько-то раз встретилось в этом документе.		
	for (itdoc = mdocWords.begin(); itdoc != mdocWords.end(); itdoc++)
	{
		// Формируем запись о слове, найденном в документе с номером i, в виде структуры Entry.						
		docEntry.doc_id = i;
		docEntry.count = itdoc->second;

		// Ищем слово, найденное в документе в частотном словаре. 
		// Если такого слова еще нет в нем, добавляем его в в частотный словарь.
		// Если уже имеется, то в значении, соответствующем этому ключу-слову, 
		// добавляем информацию о том, что данное слово имеется в этом документе.	

		// На время взаимодействия с частотным словарем ставим блокировку.
		mtxFreqDict.lock();

		itfreq = freq_dictionary.find(itdoc->first);

		if (itfreq == freq_dictionary.end())
		{
			// Такого слова еще нет в частотном словаре, добавляем его и в значении для этого слова 
			// указываем номер документа и число, показывающее сколько раз оно встретилось в документе.

			// Добавляем новый элемент в частотный словарь.	Перед этим в вектор vecdocEntryAdd, 
			// аналогичный значению элемента в freq_dictionary, добавляем docEntry.
			
			vecdocEntryAdd.push_back(docEntry);
			freq_dictionary.emplace(itdoc->first, vecdocEntryAdd);
		
			// Очищаем vecdocEntryAdd для добавления значения в следующий элемент частотного словаря.	
			vecdocEntryAdd.clear();			
		}
		else
		{
			// Такое слово уже имеется в частотном словаре, в значении для этого слова 
			// добавляем структуру docEntry, содержащую номер документа и число, 
			// показывающее сколько раз слово встретилось в этом документе.
			itfreq->second.push_back(docEntry);
		}

		// Снимаем блокировку.
		mtxFreqDict.unlock();
	}
}

// Метод для обновления и заполнения базы документов, по которой будет совершаться поиск.
// Входные параметры: вектор содержимого документов.
void InvertedIndex::UpdateDocumentBase(std::vector<std::string> input_docs)
{
	// Вектор потоков индексации документов.
	std::vector<std::thread> th_indexings; 
	int i, iSize = 0; // размер вектора с содержимым документов.
	std::string strOut; // Сообщение для пользователя.

	// Загружаем список содержимого документов.
	docs = input_docs;
	iSize = docs.size();

	// Очищаем частотный словарь перед загрузкой нового содержимого.
	freq_dictionary.clear();

	// Смотрим размер docs.
	// Если в docs нет никакого содержимого, то выводим сообщение для пользователя об этом, 
	// после чего выполнение заканчивается.
	
	if (!iSize)
	{
		std::cout << "The list of document contents is empty." << endl;			
		return;
	}

	// Устанавливаем размер вектора потоков индексации документов.
	th_indexings.resize(iSize);

	// Формируем частотный словарь.

	// Создаем и запускаем потоки индексации документов.
	for (i = 0; i < iSize; i++)
	{
		// Аргументы для потока метода индексации документов передаем через лямбда-функцию.
		th_indexings[i] = std::thread([this, i] { this->indexing(i, &docs[i]); });
	}

	// Прикрепляем потоки индексации документов к основному потоку класса.
	for (int i = 0; i < iSize; i++)
	{		
		if(th_indexings[i].joinable())
		{
			th_indexings[i].join();
		}
		else
		{
			// Если поток не удалось прилепить к основному потоку класса, выбрасываем исключение.
			// Формируем сообщение для пользователя. 
			strOut = "Error joining document indexing to main stream of InvertedIndex!";
			throw std::runtime_error(strOut);	
		}
	}

	// Выводим сообщение для пользователя о том, что база документов подготовлена для поисковых запросов.
	std::cout << "The document database has been prepared for search queries." << endl;
}

// Метод для определения количества вхождений слова в загруженной базе документов, 
// Входные параметры: слово, для которого необходимо определить частоту вхождений в базе документов.
// Возвращает подготовленный список с частотой слов.
std::vector<Entry> InvertedIndex::GetWordCount(const std::string& word)
{
	// Вектор структур Entry, соответствуюший слову word.
	// Изначально пустой.
	std::vector<Entry> vecEntryWord;
	vecEntryWord.clear();

	// Выявляем существует ли ключ-слово word в словаре freq_dictionary.
	// Если существует, присваиваем вектору vecEntryWord значение, соответствующее этому слову в  freq_dictionary.
	// В противном случае ничего не делаем, чтобы не вставлять в freq_dictionary новый элемент с пустым значением.
	if (freq_dictionary.count(word))
	{
		vecEntryWord = freq_dictionary[word];
	}
	
	return vecEntryWord;
}
