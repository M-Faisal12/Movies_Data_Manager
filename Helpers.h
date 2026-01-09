#pragma once
int Converter(string a)
{
	int temp = 0;
	for (int i = 0; i < a.length(); i++)
	{
		if ((a[i] >= 'A' and a[i] <= 'Z') || (a[i] >= 'a' and a[i] <= 'z'))
		{
			temp += a[i];
		}
	}
	return temp;
}
bool Validater(string a)
{
	if (a.empty()) return false;
	bool dot_found = false;
	for (int i = 0; i < a.length(); i++)
	{
		if (a[i] >= '0' && a[i] <= '9')
		{
			continue;
		}
		else if (a[i] == '.')
		{
			if (!dot_found)
			{
				dot_found = true;
				if (a.length() == 1) return false;
				continue;
			}
			else
			{
				return false;
			}
		}
		else
		{
			return false;
		}
	}
	return true;
}
string Validater2(string title)
{
	int count = 0;
	int count1 = 0;
	string buffer = "";
	for (int i = 0; i < title.length(); i++)
	{
		if ((title[i] >= 'A' and title[i] <= 'Z') or (title[i] >= 'a' and title[i] <= 'z') or title[i] == ' ' or (title[i]>='0' and title[i]<='9') or title[i]=='-' or title[i]==':')
		{
			if (title[i] != 32) { count++; count1 = 0; }
			else count1++;
			if (count1 > 1)continue;
			buffer += title[i];
		}
	}
	if (count == 0)return "";
	return buffer;
}
bool Equal(string a,string b)
{
	if (a.length() != b.length())return false;
	int i;
	for (i = 0; i < a.length(); i++)
	{
		if (a[i] != b[i])return false;
	}
	return true;
}
