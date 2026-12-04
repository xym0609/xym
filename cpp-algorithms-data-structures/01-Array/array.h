#pragma once
template<typename T>
class Myarray
{
private:
    static const int maxsize = 10;
    T array[maxsize];
    int last = -1;
public:
    int len()const
    {
        return last + 1;
    }
    void make_emptyarray()
    {
        this->last = -1;
    }
    bool findby_key(int key,T&value)const
    {
        if (key<0 || key>last)
        {
            return false;
        }
        value = array[key];
        return true;
    }
    int findby_value(const T& value)const
    {
        for (int i = 0;i <= last;i++)
        {
            if (this->array[i] == value)
            {
                return i;
            }
        }
        return -1;
    }
    bool m_insert(int pos,const T &value)
    {
        if (pos<0 || pos>last + 1 || last == maxsize - 1)
        {
            return false;
        }
        for (int i = last;i >= pos;i--)
        {
            array[i + 1] = array[i];
        }
        array[pos] = value;
        last++;
        return true;
    }
    bool m_delete(int pos)
    {
        if (pos<0 || pos>last || last == -1)
        {
            return false;
        }
        for (int i = pos;i < last;i++)
        {
            array[i] = array[i + 1];
        }
        last--;
        return true;
    }
};
