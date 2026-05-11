ex00
-------------
here im using std::map as std::map<std::string, double>
a map stores elements in key-value pairs and automatically sorts them based on the key. since strings representing YYYY-MM-DD sort chronologically (like "2011-01-09" > "2011-01-03"), the dates inside the database are ordered
the subject states: "If the date used in the input does not exist in your DB then you must use the closest date contained in your DB. Be careful to use the lower date and not the upper one."

i solve this using std::map::upper_bound(key)

	upper_bound searches the map and returns an iterator pointing to the first date that is strictly greater than the target date

	since we want the closest lower or equal date we simply decrement the iterator (--it;) this shifts the pointer back to the exact match or the closest previous date available

	edge case" if upper_bound returns _db.begin() it means our target date is older than the very first entry in the database so i handle this by  just throwing an error

ex01
-------------
obviously we cant use maps but it does not matter. we can just use stack
okay so how this shit works. rpn is acoustic and does not need any parentheses
if we want to calculate (8 * 9) - 9 the rpn string is 8 9 * 9 -

	read 8 -> push to stack

	read 9 -> push to stack

	read * -> pop 9, pop 8 multiply them (8 * 9 = 72) push 72 to stack

	read 9 -> push to stack

	read - -> pop 9, pop 72. subtract them (72 - 9 = 63) push 63 to stack

	reached the end pop 63 and print it

the pop order

when we pop items off the stack for subtraction or division the order matters
if the stack has [10] then [2] (with 2 on top) and we hit a /:

	val2 = stack.top() gets 2

	val1 = stack.top() gets 10

	we must calculate val1 / val2 (10 / 2), NOT val2 / val1 (2 / 10)

string streams:

we used std::istringstream iss(expression)
this behaves just like std::cin calling iss >> token auto skips over all spaces and extracts the numbers and ops into strings


the subject states: "The numbers used in this operation and passed as arguments will always be less than 10."
my code handles this the following way: if (token.length() == 1 && std::isdigit(token[0]))
if a user tries to pass 12 or 10 the token length will be 2. it will bypass the number check hit the else block and  throw an error

ex02
-------------
this will be the death of me.