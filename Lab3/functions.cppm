export module functions;
import std;
import classes;

std::vector<std::vector<int>> gen_100_arrays(int count_arrays, int size)
{
    std::random_device seed;
    std::mt19937 generator(seed());
    std::uniform_int_distribution<int> dist(-100, 100);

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

template <typename T>
stats LinkedList<T>::insertion_sort()
{
    stats result;

    if (_head == nullptr || _head->_next == nullptr)
    {
        return result;
    }

    Node<T>* cur = _head->_next;

    while (cur != nullptr)
    {
        Node<T>* next = cur->_next;

        Node<T>* position = cur->_prev;

        while (position != _head)
        {
            ++result.comparison_count;
            if (position->_data <= cur->_data)
            {
                break;
            }

            position = position->_prev;
        }

        if (position != cur->_prev)
        {
            cur->_prev->_next = cur->_next;
            if (cur->_next != nullptr)
            {
                cur->_next->_prev = cur->_prev;
            }
            else
            {
                _tail = cur->_prev;
            }

            cur->_prev = position;

            if (position == nullptr)
            {
                cur->_next = _head;
                _head->_prev = cur;
                _head = cur;
            }
            else
            {
                cur->_next = position->_next;
                if (position->_next != nullptr)
                {
                    position->_next->_prev = cur;
                }
                else
                {
                    _tail = cur;
                }
                position->_next = cur;
            }
        }
        cur = next;
    }
    return result;
}

stats shaker_sort(std::vector<int>& vec)
{
    stats result;
    if (vec.size() < 2)
    {
        return result;
    };

    int right = vec.size() - 1;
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