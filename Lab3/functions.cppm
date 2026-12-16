export module functions;
import std;
import classes;

std::vector<std::vector<int>> gen_100_arrays(int size)
{
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> dist(-100, 100);
    int count_arrays = 100;
    std::vector<std::vector<int>> all_arrays;
    all_arrays.reserve(count_arrays);

    for (int i = 0; i < count_arrays; ++i)
    {
        std::vector<int> current_array;
        current_array.reserve(size);

        for (int j = 0; j < size; ++j)
        {
            current_array.push_back(dist(generator));
        }
        all_arrays.push_back(current_array);
    }
    return all_arrays;
}

std::vector<std::vector<int>> gen_sorted_arrays(int size)
{
    int count_arrays = 100;
    std::vector<std::vector<int>> all_arrays;
    all_arrays.reserve(count_arrays);

    for (int i = 0; i < count_arrays; ++i)
    {
        std::vector<int> current_array;
        current_array.reserve(size);

        for (int j = 0; j < size; ++j)
        {
            current_array.push_back(j);
        }
        all_arrays.push_back(current_array);
    }
    return all_arrays;
}

std::vector<std::vector<int>> gen_reverse_sorted_arrays(int size)
{
    int count_arrays = 100;
    std::vector<std::vector<int>> all_arrays;
    all_arrays.reserve(count_arrays);

    for (int i = 0; i < count_arrays; ++i)
    {
        std::vector<int> current_array;
        current_array.reserve(size);

        for (int j = size; j > 0; --j)
        {
            current_array.push_back(j);
        }
        all_arrays.push_back(current_array);
    }
    return all_arrays;
}

std::pair<double, double> calculate_average_stats(const std::vector<stats>& all_stats)
{
    if (all_stats.empty())
    {
        return { 0.0, 0.0 };
    }

    size_t total_comparisons = 0;
    size_t total_copies = 0;

    for (const auto& s : all_stats)
    {
        total_comparisons += s.comparison_count;
        total_copies += s.copy_count;
    }

    double avg_comparisons = static_cast<double>(total_comparisons) / all_stats.size();
    double avg_copies = static_cast<double>(total_copies) / all_stats.size();

    return { avg_comparisons, avg_copies };
}

stats shaker_sort(std::vector<int>& vec)
{
    stats result;
    if (vec.size() < 2)
    {
        return result;
    };

    int right = static_cast<int>(vec.size()) - 1;
    int left = 0;
    while (left < right)
    {
        for (int i = left; i < right; ++i)
        {
            ++result.comparison_count;
            if (vec[i] > vec[i + 1])
            {
                int tmp = vec[i];
                vec[i] = vec[i + 1];
                vec[i + 1] = tmp;
                result.copy_count += 3;
            }
        }
        --right;

        for (int i = right; i > left; --i)
        {
            ++result.comparison_count;
            if (vec[i - 1] > vec[i])
            {
                int tmp = vec[i - 1];
                vec[i - 1] = vec[i];
                vec[i] = tmp;
                result.copy_count += 3;
            }
        }
        ++left;
    };
    return result;
}

void sift_down(std::vector<int>& vec, int heap_size, int root, stats& result)
{
    while (true)
    {
        int largest = root;
        int right = 2 * root + 2;
        int left = 2 * root + 1;

        if (left < heap_size)
        {
            ++result.comparison_count;
            if (vec[left] > vec[largest])
            {
                largest = left;
            }
        }

        if (right < heap_size)
        {
            ++result.comparison_count;
            if (vec[right] > vec[largest])
            {
                largest = right;
            }
        }

        if (largest == root)
        {
            break;
        }

        int temp = vec[root];
        vec[root] = vec[largest];
        vec[largest] = temp;

        result.copy_count += 3;
        root = largest;
    }
}

stats heap_sort(std::vector<int>& vec)
{
    stats result;
    int n = static_cast<int>(vec.size());

    if (n < 2)
    {
        return result;
    };

    for (int i = n / 2 - 1; i >= 0; --i)
    {
        sift_down(vec, n, i, result);
    }

    for (int i = n - 1; i > 0; --i)
    {
        int temp = vec[0];
        vec[0] = vec[i];
        vec[i] = temp;
        result.copy_count += 3;

        sift_down(vec, i, 0, result);
    }

    return result;
}

export void insertion_sort_by_list()
{
    std::vector<int> sizes = { 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 25000, 50000 };
    std::cout << "--- Normal Case ---\n";
    std::cout << std::left << std::setw(10) << "Cur_size" << std::setw(20) << "Average" << std::setw(20) << "Average_copy" << "\n";
    int num_arr = 100;
    for (int cur_size : sizes)
    {
        std::vector<std::vector<int>> arrays = gen_100_arrays(cur_size);
        std::vector<stats> all_stats;
        all_stats.reserve(num_arr);

        for (auto& arr : arrays)
        {
            all_stats.push_back(insertion_sort(arr));
        }

        auto [average, average_copy] = calculate_average_stats(all_stats);

        std::cout << std::left << std::setw(10) << cur_size << std::setw(20) << average << std::setw(20) << average_copy << "\n";
    }
}

export void insertion_sort_by_good_list()
{
    std::vector<int> sizes = { 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 25000, 50000 };
    int num_arr = 100;
    std::cout << "--- Best Case ---\n";
    std::cout << std::left << std::setw(10) << "Cur_size" << std::setw(20) << "Average" << std::setw(20) << "Average_copy" << "\n";

    for (int cur_size : sizes)
    {
        std::vector<std::vector<int>> arrays = gen_sorted_arrays(cur_size);
        std::vector<stats> all_stats;
        all_stats.reserve(num_arr);

        for (auto& arr : arrays)
        {
            all_stats.push_back(insertion_sort(arr));
        }

        auto [average, average_copy] = calculate_average_stats(all_stats);

        std::cout << std::left << std::setw(10) << cur_size << std::setw(20) << average << std::setw(20) << average_copy << "\n";
    }
}

export void insertion_sort_reversed_list()
{
    std::vector<int> sizes = { 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 25000, 50000 };
    int num_arr = 100;
    std::cout << "--- Worst Case ---\n";
    std::cout << std::left << std::setw(10) << "Cur_size" << std::setw(20) << "Average" << std::setw(20) << "Average_copy" << "\n";

    for (int cur_size : sizes)
    {
        std::vector<std::vector<int>> arrays = gen_reverse_sorted_arrays(cur_size);
        std::vector<stats> all_stats;
        all_stats.reserve(num_arr);

        for (auto& arr : arrays)
        {
            all_stats.push_back(insertion_sort(arr));
        }

        auto [average, average_copy] = calculate_average_stats(all_stats);

        std::cout << std::left << std::setw(10) << cur_size << std::setw(20) << average << std::setw(20) << average_copy << "\n";
    }
}

export void shaker_sort_demo()
{
    std::vector<int> sizes = { 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 25000, 50000 };
    int num_arr = 100;
    std::cout << "--- Normal Case ---\n";
    std::cout << std::left << std::setw(10) << "Cur_size" << std::setw(20) << "Average" << std::setw(20) << "Average_copy" << "\n";

    for (int cur_size : sizes)
    {
        std::vector<std::vector<int>> arrays = gen_100_arrays(cur_size);
        std::vector<stats> all_stats;
        all_stats.reserve(num_arr);

        for (auto& arr : arrays)
        {
            stats result = shaker_sort(arr);
            all_stats.push_back(result);
        }
        auto [average, average_copy] = calculate_average_stats(all_stats);
        std::cout << std::left << std::setw(10) << cur_size << std::setw(20) << average << std::setw(20) << average_copy << "\n";
    }
}

export void shaker_sort_sorted_array()
{
    std::vector<int> sizes = { 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 25000, 50000 };
    int num_arr = 100;
    std::cout << "--- Best Case ---\n";
    std::cout << std::left << std::setw(10) << "Cur_size" << std::setw(20) << "Average" << std::setw(20) << "Average_copy" << "\n";

    for (int cur_size : sizes)
    {
        std::vector<std::vector<int>> arrays = gen_sorted_arrays(cur_size);
        std::vector<stats> all_stats;
        all_stats.reserve(num_arr);

        for (auto& arr : arrays)
        {
            std::vector<int> arr_copy = arr;
            stats result = shaker_sort(arr_copy);

            all_stats.push_back(result);
        }

        auto [average, average_copy] = calculate_average_stats(all_stats);

        std::cout << std::left << std::setw(10) << cur_size << std::setw(20) << average << std::setw(20) << average_copy << "\n";
    }
}

export void shaker_sort_reversed_array()
{
    std::vector<int> sizes = { 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 25000, 50000 };
    int num_arr = 100;
    std::cout << "--- Worst Case ---\n";
    std::cout << std::left << std::setw(10) << "Cur_size" << std::setw(20) << "Average" << std::setw(20) << "Average_copy" << "\n";

    for (int cur_size : sizes)
    {
        std::vector<std::vector<int>> arrays = gen_reverse_sorted_arrays(cur_size);
        std::vector<stats> all_stats;
        all_stats.reserve(num_arr);

        for (auto& arr : arrays)
        {
            stats result = shaker_sort(arr);
            all_stats.push_back(result);
        }
        auto [average, average_copy] = calculate_average_stats(all_stats);
        std::cout << std::left << std::setw(10) << cur_size << std::setw(20) << average << std::setw(20) << average_copy << "\n";
    }
}

export void heap_sort_demo()
{
    std::vector<int> sizes = { 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 25000, 50000 };
    int num_arr = 100;
    std::cout << "--- Normal Case ---\n";
    std::cout << std::left << std::setw(10) << "Cur_size" << std::setw(20) << "Average" << std::setw(20) << "Average_copy" << "\n";
    for (auto& cur_size : sizes)
    {
        std::vector<std::vector<int>> arrays = gen_100_arrays(cur_size);

        std::vector<stats> all_stats;
        all_stats.reserve(num_arr);
        for (auto& arr : arrays)
        {
            stats result = heap_sort(arr);
            all_stats.push_back(result);
        }
        auto [average, average_copy] = calculate_average_stats(all_stats);
        std::cout << std::left << std::setw(10) << cur_size << std::setw(20) << average << std::setw(20) << average_copy << "\n";
    }
}

export void heap_sort_sorted_array()
{
    std::vector<int> sizes = { 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 25000, 50000 };
    int num_arr = 100;
    std::cout << "--- Best Case ---\n";
    std::cout << std::left << std::setw(10) << "Cur_size" << std::setw(20) << "Average" << std::setw(20) << "Average_copy" << "\n";

    for (int cur_size : sizes)
    {
        std::vector<std::vector<int>> arrays = gen_sorted_arrays(cur_size);
        std::vector<stats> all_stats;
        all_stats.reserve(num_arr);

        for (auto& arr : arrays)
        {
            std::vector<int> arr_copy = arr;
            stats result = heap_sort(arr_copy);

            all_stats.push_back(result);
        }

        auto [average, average_copy] = calculate_average_stats(all_stats);

        std::cout << std::left << std::setw(10) << cur_size << std::setw(20) << average << std::setw(20) << average_copy << "\n";
    }
}

export void heap_sort_reversed_array()
{
    std::vector<int> sizes = { 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 25000, 50000 };
    int num_arr = 100;
    std::cout << "--- Worst Case ---\n";
    std::cout << std::left << std::setw(10) << "Cur_size" << std::setw(20) << "Average" << std::setw(20) << "Average_copy" << "\n";

    for (int cur_size : sizes)
    {
        std::vector<std::vector<int>> arrays = gen_reverse_sorted_arrays(cur_size);
        std::vector<stats> all_stats;
        all_stats.reserve(num_arr);

        for (auto& arr : arrays)
        {
            std::vector<int> arr_copy = arr;
            stats result = heap_sort(arr_copy);

            all_stats.push_back(result);
        }

        auto [average, average_copy] = calculate_average_stats(all_stats);

        std::cout << std::left << std::setw(10) << cur_size << std::setw(20) << average << std::setw(20) << average_copy << "\n";
    }
}

export void save_all_results_to_csv()
{
    std::ofstream file("C:\\ADS\\lab3\\results.csv");

    if (!file.is_open())
    {
        std::cerr << "Ошибка: не удалось открыть файл для записи!\n";
        return;
    }

    file << "Algorithm,ArrayType,Size,Comparisons,Copies\n";

    std::vector<int> sizes = { 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 25000, 50000 };

    for (int cur_size : sizes)
    {
        std::vector<std::vector<int>> r_arrays = gen_100_arrays(cur_size);
        std::vector<std::vector<int>> s_arrays = gen_sorted_arrays(cur_size);
        std::vector<std::vector<int>> rev_arrays = gen_reverse_sorted_arrays(cur_size);

        std::vector<stats> r_stats, s_stats, rev_stats;

        for (auto& arr : r_arrays) { LinkedList<int> l = vector_to_list<int>(arr); r_stats.push_back(l.insertion_sort()); }
        for (auto& arr : s_arrays) { LinkedList<int> l = vector_to_list<int>(arr); s_stats.push_back(l.insertion_sort()); }
        for (auto& arr : rev_arrays) { LinkedList<int> l = vector_to_list<int>(arr); rev_stats.push_back(l.insertion_sort()); }

        auto [rc, rcop] = calculate_average_stats(r_stats);
        auto [sc, scop] = calculate_average_stats(s_stats);
        auto [rvc, rvcop] = calculate_average_stats(rev_stats);

        file << "Insertion,Random," << cur_size << "," << rc << "," << rcop << "\n";
        file << "Insertion,Sorted," << cur_size << "," << sc << "," << scop << "\n";
        file << "Insertion,Reverse," << cur_size << "," << rvc << "," << rvcop << "\n";

        std::cout << "Insertion size " << cur_size << " done.\n";
    }

    for (int cur_size : sizes)
    {
        std::vector<std::vector<int>> r_arrays = gen_100_arrays(cur_size);
        std::vector<std::vector<int>> s_arrays = gen_sorted_arrays(cur_size);
        std::vector<std::vector<int>> rev_arrays = gen_reverse_sorted_arrays(cur_size);

        std::vector<stats> r_stats, s_stats, rev_stats;

        for (auto& arr : r_arrays) { std::vector<int> c = arr; r_stats.push_back(shaker_sort(c)); }
        for (auto& arr : s_arrays) { std::vector<int> c = arr; s_stats.push_back(shaker_sort(c)); }
        for (auto& arr : rev_arrays) { std::vector<int> c = arr; rev_stats.push_back(shaker_sort(c)); }

        auto [rc, rcop] = calculate_average_stats(r_stats);
        auto [sc, scop] = calculate_average_stats(s_stats);
        auto [rvc, rvcop] = calculate_average_stats(rev_stats);

        file << "Shaker,Random," << cur_size << "," << rc << "," << rcop << "\n";
        file << "Shaker,Sorted," << cur_size << "," << sc << "," << scop << "\n";
        file << "Shaker,Reverse," << cur_size << "," << rvc << "," << rvcop << "\n";

        std::cout << "Shaker size " << cur_size << " done.\n";
    }

    for (int cur_size : sizes)
    {
        std::vector<std::vector<int>> r_arrays = gen_100_arrays(cur_size);
        std::vector<std::vector<int>> s_arrays = gen_sorted_arrays(cur_size);
        std::vector<std::vector<int>> rev_arrays = gen_reverse_sorted_arrays(cur_size);

        std::vector<stats> r_stats, s_stats, rev_stats;

        for (auto& arr : r_arrays) { std::vector<int> c = arr; r_stats.push_back(heap_sort(c)); }
        for (auto& arr : s_arrays) { std::vector<int> c = arr; s_stats.push_back(heap_sort(c)); }
        for (auto& arr : rev_arrays) { std::vector<int> c = arr; rev_stats.push_back(heap_sort(c)); }

        auto [rc, rcop] = calculate_average_stats(r_stats);
        auto [sc, scop] = calculate_average_stats(s_stats);
        auto [rvc, rvcop] = calculate_average_stats(rev_stats);

        file << "Heap,Random," << cur_size << "," << rc << "," << rcop << "\n";
        file << "Heap,Sorted," << cur_size << "," << sc << "," << scop << "\n";
        file << "Heap,Reverse," << cur_size << "," << rvc << "," << rvcop << "\n";

        std::cout << "Heap size " << cur_size << " done.\n";
    }

    file.close();
}