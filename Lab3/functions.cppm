export module functions;
import std;
import classes;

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

