#include<stack>
#include<iostream>
#include<map>

std::stack<int> A;
std::stack<int> B;
std::stack<int> C;

std::map<char, std::stack<int>*> stacks =
{
	{'A', &A},
	{'B', &B},
	{'C', &C}
};

void print_pillar()
{
	std::cout << " | $ | ";
}

void print_space()
{
	std::cout << "_____";
}

void print_one_row_of_stack(const std::stack<int>&s, int max_size)
{
	int size = max_size;

	if (s.empty())
	{

		for (int i = 0; i < size; i++)
		{
			std::cout << ' ';
		}
		
		std::cout << " ";
		print_pillar();
		std::cout << " ";
		for (int i = 0; i < size; i++)
		{
			std::cout << ' ';
		}
		return;
	}

	for (int i = 0; i < size - s.top(); i++)
	{
		std::cout << ' ';
	}

	std::cout << '(';

	for (int i = 0; i < s.top(); i++)
	{
		std::cout << '0';
	}

	print_pillar();

	for (int i = 0; i < s.top(); i++)
	{
		std::cout << '0';
	}

	std::cout << ')';

	for (int i = 0; i < size - s.top(); i++)
	{
		std::cout << ' ';
	}
}

void print_full_row(const std::stack<int>& A, const std::stack<int>& B, const std::stack<int>& C, int max_size)
{
	print_one_row_of_stack(A, max_size);
	print_space();

	print_one_row_of_stack(B, max_size);
	print_space();

	print_one_row_of_stack(C, max_size);
	std::cout << '\n';
}

std::string input_request()
{
	std::cout << "Enter 2 Letter command(e.g. 'AB' ): ";

	std::string command;
	std::cin >> command;

	std::cout << '\n';

	if (command.size() > 2)
	{
		std::cout << "Input only 2 Letters: ";
		return input_request();
	}

	if (command != "AB" &&
		command != "AC" &&
		command != "BA" &&
		command != "BC" &&
		command != "CA" &&
		command != "CB")
	{
		std::cout << "Invalid input, try again: ";
		return input_request();
	}
	char from = command[0];
	if (stacks[from]->empty())
	{
		std::cout << "Cannot take from empty stack, try again: ";
		return input_request();
	}

	return command;
}

void edit_stacks(const std::string command)
{
	char from = command[0];
	char to = command[1];
	
	stacks[to]->push(stacks[from]->top());

	stacks[from]->pop();

}

void fill_stacks_with_zeros(int max_size)
{
	
	std::cout << '\n';
	std::cout << "A: " << '\n';
	for (int i = 0; i < max_size - A.size(); ++i)
	{
		if (!A.empty())
		std::cout << A.top() << '\n';
		A.push(0);
	}

	std::cout << '\n';
	std::cout << "B: " << '\n';
	for (int i = 0; i < max_size - B.size(); ++i)
	{
		if (!B.empty())
		std::cout << B.top() << '\n';
		B.push(0);
	}

	std::cout << '\n';
	std::cout << "C: " << '\n';
	for (int i = 0; i < max_size - C.size(); ++i)
	{
		if (!C.empty())
		std::cout << C.top() << '\n';
		C.push(0);
	}
}

void copy_elements_and_pop(
	std::stack<int>& tmp_A, std::stack<int>& tmp_B, std::stack<int>& tmp_C, 
	std::stack<int>& A, std::stack<int>& B, std::stack<int>& C)
	//first 3 are destination
{

	if(!A.empty())
	{
		if (A.top() != 0)
			tmp_A.push(A.top());
		A.pop();
	}
	
	if (!B.empty())
	{
		if (B.top() != 0)
			tmp_B.push(B.top());
		B.pop();
	}
	if (!C.empty())
	{

		if (C.top() != 0)
			tmp_C.push(C.top());
		C.pop();
	}
} 

void begin_play()
{
	int max_size = A.size();
	std::stack<int>tmp_A, tmp_B, tmp_C;
	bool C_is_full = false;
	//Push 0s to fill the stacks 
	//Every "Size" times print_full_row
	//Use temp stack to store stack's data without 0s
	//End with command input, then edit based on command
	//repeat until C is full
	while (!C_is_full)
	{
		fill_stacks_with_zeros(max_size);

		for (int i = 0; i < max_size; i++)						//novo
		{
			std::cout << A.top() << '\n';
			tmp_A.push(A.top());
			A.pop();
		}

		for (int i = 0; i < max_size; ++i)					 // novo
		{
			print_full_row(tmp_A, tmp_B, tmp_C, max_size);
			if (!tmp_A.empty())
				tmp_A.pop();
			if (!tmp_B.empty())
				tmp_B.pop();
			if (!tmp_A.empty())
				tmp_B.pop();
			//copy_elements_and_pop(tmp_A, tmp_B, tmp_C, A, B, C);
		}
		
		//count C
		if (tmp_C.size() == max_size)
		{
			C_is_full = true;
			std::cout << "Completed!" << std::endl;
			break;
		}
		for(int i = 0; i < max_size; i++)
		//copy_elements_and_pop(A, B, C, tmp_A, tmp_B, tmp_C);
		
		std::string command = input_request();
		edit_stacks(command);
		
	}
}	

int main()
{
	int size;
	std::cout << "Enter Stack size: " << '\n';
	std::cin >> size;

	for (int i = size; i > 0; --i)
		A.push(i);
	begin_play();

	return 0;
}