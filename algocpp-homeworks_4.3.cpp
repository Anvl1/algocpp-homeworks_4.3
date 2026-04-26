#include <iostream>

void print_dynamic_array(int* arr, int logical_size, int actual_size)
{
    for (int i = 0; i < actual_size; ++i)
    {
        if (i < logical_size)
        {
            std::cout << arr[i] << " ";
        }
        else
        {
            std::cout << "_ ";
        }
    }
    std::cout << std::endl;
}

int* remove_dynamic_array_head(int* arr, int& logical_size, int& actual_size) {
    if (logical_size <= 0)
    {
        return nullptr; // Массив пустой
    }

    logical_size--;

    if (logical_size > actual_size / 3)
    {
        // Сдвигаем элементы влево
        for (int i = 0; i < logical_size; ++i)
        {
            arr[i] = arr[i + 1];
        }
        return arr; // Возвращаем тот же массив
    }
    else
    {
        // Создаем новый массив в 3 раза меньше
        int new_actual_size = actual_size / 3;
        int* new_arr = new int[new_actual_size];

        for (int i = 0; i < logical_size; ++i)
        {
            new_arr[i] = arr[i + 1]; // Сдвигаем элементы
        }

        // Освобождаем старый массив
        delete[] arr;

        // Обновляем фактический размер
        actual_size = new_actual_size;

        return new_arr;
    }
}

int main()
{
    int actual_size, logical_size;

    // Ввод фактического и логического размеров массива
    while (true)
    {
        std::cout << "Введите фактический размер массива: ";
        std::cin >> actual_size;

        std::cout << "Введите логический размер массива: ";
        std::cin >> logical_size;

        if (logical_size > actual_size)
        {
            std::cout << "Ошибка! Логический размер массива не может превышать фактический!" << std::endl;
        }
        else
        {
            break;
        }
    }

    // Создаем динамический массив
    int* arr = new int[actual_size];

    // Ввод элементов массива
    for (int i = 0; i < logical_size; ++i)
    {
        std::cout << "Введите arr[" << i << "]: ";
        std::cin >> arr[i];
    }

    // Вывод массива
    std::cout << "Динамический массив: ";
    print_dynamic_array(arr, logical_size, actual_size);

    // Удаление элементов по запросу пользователя
    while (true)
    {
        std::string response;
        std::cout << "Удалить первый элемент? ";
        std::cin >> response;

        if (response == "да")
        {
            if (logical_size <= 0)
            {
                std::cout << "Невозможно удалить первый элемент, так как массив пустой. До свидания!" << std::endl;
                break;
            }

            arr = remove_dynamic_array_head(arr, logical_size, actual_size);
            std::cout << "Динамический массив: ";
            print_dynamic_array(arr, logical_size, actual_size);
        }
        else
        {
            std::cout << "Спасибо! Ваш динамический массив: ";
            print_dynamic_array(arr, logical_size, actual_size);
            break;
        }
    }

    // Освобождаем память
    delete[] arr;

    return 0;
}