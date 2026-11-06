ex00
-------------
here im using std::map as std::map<std::string, double>
a map stores elements in key-value pairs and automatically sorts them based on the key. since strings representing YYYY-MM-DD sort chronologically (like "2011-01-09" > "2011-01-03"), the dates inside the database are ordered
the subject states: "If the date used in the input does not exist in your DB then you must use the closest date contained in your DB. Be careful to use the lower date and not the upper one."

i solve this using std::map::upper_bound(key)

	upper_bound searches the map and returns an iterator pointing to the first date that is strictly greater than the target date

	since we want the closest lower or equal date we simply decrement the iterator (--it;) this shifts the pointer back to the exact match or the closest previous date available

	edge case" if upper_bound returns _db.begin() it means our target date is older than the very first entry in the database so i handle this by  just throwing an error

value check with strtod:
strtod gives back endptr = where it stopped reading
	if endptr is still at the start nothing was read -> "" or "f" -> error (before this fix an empty value counted as 0)
	a single f at the end is skipped so "1.5f" works like a float
	anything left after that ("1.2.3", "1fabc") -> error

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

overflow:
the subject says the result does NOT have to stay under 10, so results can get big. "9 9 * 9 * ..." eventually doesnt fit an int and used to print a garbage number
now every op is done in a long (int * int always fits in a long) and if the result doesnt fit back into an int -> Error

ex02
-------------
this will be the death of me.

the subject wants the ford johnson algo (aka merge insertion sort). its a sorting algo made to use as few comparisons as possible. its not the fastest in real life, the point is comparing the least amount of times
i followed this guide: https://dev.to/emuminov/human-explanation-and-step-by-step-visualisation-of-the-ford-johnson-algorithm-5g91
the guide calls them main and pend, i renamed them to sortedLine and waiting bc thats what they are

containers: map is in ex00, stack in ex01 so here its std::vector and std::deque
(std::stack uses a deque inside by default, so ex01 declares it as std::stack<int, std::list<int> > to run on a list and keep deque free)
the sort is written twice (sortVector and sortDeque) because the subject says to avoid a generic function. inside sortDeque sortedLine and waiting are deques too

why vector AND deque
-------------

yes they do the exact same thing and thats the point. its a comparison
the 2 containers dont work together to sort. we sort the SAME numbers twice, once in each container, and time both

    ./PmergeMe 3 5 9 7 4

      copy 1 of the numbers -> into a vector -> ford johnson -> stop the clock -> 31 us
      copy 2 of the numbers -> into a deque  -> ford johnson -> stop the clock -> 45 us

thats what the last 2 lines of the output are. they only make sense if both did the same work, the only thing that changes is the box the numbers sit in

think of 2 people running the same route, one in running shoes one in boots. same route same steps, only the shoes are different. so you see how much the shoes matter
	route = ford johnson
	shoes = vector or deque

so whats actually different? only how the numbers sit in memory

    vector:  [3][5][9][7][4]                  1 block, all next to each other

    deque:   [3][5]   [9][7]   [4]            separate chunks
               ^        ^        ^
               +--------+--------+-- a little table that knows where every chunk is

when the code does arr[i]
	vector -> goes straight to the spot
	deque  -> first checks which chunk its in, then goes to the spot
same answer, the deque just does a bit more work every time. with 3000 numbers that adds up so you can see it in the times

why the code is written twice: the subject says "It is strongly advised to implement your algorithm for each container and thus to avoid using a generic function"
normally i would just write 1 template. here its copy paste on purpose

tldr:
	the subject wants the same algo on 2 different containers so i can compare how the container changes the speed. vector is usually faster bc its memory is 1 continuous block, the deque is split into chunks

the names
-------------

	element    = a few numbers glued together. at the start 1 number, then 2, 4, 8 ... (elemSize)
	b and a    = in a pair of elements b is the smaller one and a the bigger one. b1 a1 b2 a2 b3 a3 ...
	partner    = the a of a b. b2s partner is a2. a b is ALWAYS smaller than its partner
	sortedLine = the sorted line we build (the guide calls it main)
	waiting    = the bs that still hafta get into the line (the guide calls it pend)
	partnerOf  = for every waiting b, where its partner is
	odd b      = the element left without a pair. it waits like a normal b, it just has no partner
	leftover   = numbers at the end that are too few to make a full element. they just chill at the end

elements grow
-------------

the numbers never leave the container. we just look at them in bigger and bigger chunks

    elemSize 1    [3] [8]                  1 number  = 1 element
                    \ /
    elemSize 2    [3 8] [1 15]             the pair from before glued into 1 element
                       \ /
    elemSize 4    [3 8 1 15]               the pair of pairs glued into 1 element
                          ^^
                          the LAST number is always the biggest -> the only one we ever compare

when we swap 2 elements the whole block moves (std::swap_ranges) so stuff that belongs together never gets split


the whole thing in 1 picture: ./PmergeMe 8 3 15 1 12 6 4 10 2 14 9
-------------

(real trace of my code. [ ] = 1 element, numbers outside [ ] = leftovers)

             going DOWN = pair up                         coming back UP = put the waiting ones in

    lvl 1   [8][3][15][1][12][6][4][10][2][14][9]           1 2 3 4 6 8 9 10 12 14 15    <- DONE
                 \                                                 /
    lvl 2         [3 8][1 15][6 12][4 10][2 14] 9      [3 8][4 10][6 12][2 14][1 15] 9
                       \                                     /
    lvl 3               [3 8 1 15][4 10 6 12] 2 14 9   [4 10 6 12][3 8 1 15] 2 14 9
                              \                           /
    lvl 4                      [4 10 6 12 3 8 1 15] 2 14 9
                                only 1 element -> STOP


going down
-------------

LEVEL 1 - elemSize 1. 11 elements = 5 pairs + 1 odd

      8   3       15   1       12   6       4   10      2   14      9
       \ /          \ /          \ /          \ /         \ /       |
      8 > 3       15 > 1       12 > 6       4 < 10      2 < 14     no pair
      SWAP         SWAP         SWAP          ok          ok        (odd)
        |            |            |           |           |         |
    +-------+   +--------+   +--------+   +--------+  +--------+  +---+
    | 3   8 |   | 1   15 |   | 6   12 |   | 4   10 |  | 2   14 |  | 9 |
    +-------+   +--------+   +--------+   +--------+  +--------+  +---+
      b   a       b    a       b    a       b    a      b    a

LEVEL 2 - elemSize 2. 5 elements = 2 pairs + 1 odd, the 9 doesnt fit anymore -> leftover

    +-------+   +--------+     +--------+   +--------+     +--------+
    | 3   8 |   | 1   15 |     | 6   12 |   | 4   10 |     | 2   14 |     9
    +-------+   +--------+     +--------+   +--------+     +--------+
          \           /               \           /           odd       leftover
           8   <   15                  12   >   10
               ok                          SWAP
                                        v
    +--------------------+     +--------------------+     +--------+
    | 3   8  |  1   15   |     | 4   10  |  6   12  |     | 2   14 |     9
    +--------------------+     +--------------------+     +--------+

LEVEL 3 - elemSize 4. 2 elements = 1 pair, 2 14 9 dont fit -> leftovers

    +--------------------+     +--------------------+
    | 3   8   1   15     |     | 4   10   6   12    |     2 14 9
    +--------------------+     +--------------------+
                  \                          /
                   15        >             12
                              SWAP
                               v
    +--------------------------------------------+
    | 4   10   6   12     |     3   8   1   15   |     2 14 9
    +--------------------------------------------+

LEVEL 4 - elemSize 8. only 1 element, nothing to pair -> STOP, start going back up


coming back up
-------------

LEVEL 3 again: sortedLine = [4 10 6 12] [3 8 1 15], nobody waiting. nothing to do

LEVEL 2 again:

    [4 10] [6 12] [3 8] [1 15] [2 14]    9
      b1     a1     b2    a2     b3      leftover

                  sortedLine:   [4 10]   [6 12]   [1 15]
                                  b1       a1       a2
                                                    |  partners
                     waiting:            [3 8]      |
                                           b2 ------+
                                         [2 14]
                                           b3   (odd, no partner -> can go anywhere)

    jacobsthal 3 -> first b3, then b2

    b3 = [2 14]   no partner -> look at the whole line, compare the last numbers

                +-------------------------+
                | [4 10]  [6 12]  [1 15]  |
                +-------------------------+
                           ^
                    14 > 12  go right
                                   ^
                            14 < 15  go left
                                  v
                  [4 10]  [6 12] [2 14] [1 15]

    b2 = [3 8]   partner is [1 15] -> only look left of it

                +------------------------+
                | [4 10]  [6 12]  [2 14] |  [1 15]
                +------------------------+
                           ^
                    8 < 12  go left
                   ^
             8 < 10  go left
                v
           [3 8] [4 10] [6 12] [2 14] [1 15]

    unglue the elements -> [3 8] [4 10] [6 12] [2 14] [1 15]  9

LEVEL 1 again: the big one

    3  8  4  10  6  12  2  14  1  15  9
    b1 a1 b2 a2  b3 a3  b4 a4  b5 a5  b6 (odd)

    sortedLine:   3    8    10    12    14    15          <- already sorted thanks to the recursion
                  b1   a1   a2    a3    a4    a5
                            |     |     |     |
       waiting:             4     6     2     1     9
                            b2    b3    b4    b5    b6 (no partner)

    every b holds hands with its partner and knows "im smaller than the one above me"
    b1 is smaller than a1 which is the smallest a -> b1 is already in the line for free

  jacobsthal 3 -> b3, b2

    b3 = 6   partner 12

        +--------------+
        |  3   8   10  |  12   14   15
        +--------------+
               ^
          6 < 8  go left
           ^
      6 > 3  go right
             v
           3   6   8   10   12   14   15                    2 comparisons

    b2 = 4   partner 10

        +-------------+
        |  3   6   8  |  10   12   14   15
        +-------------+
               ^
          4 < 6  go left
           ^
      4 > 3  go right
             v
           3   4   6   8   10   12   14   15               2 comparisons

  jacobsthal 5 -> b5, b4

    b5 = 1   partner 15

        +-----------------------------------+
        |  3   4   6   8   10   12   14     |  15
        +-----------------------------------+
                       ^
                  1 < 8  go left
               ^
          1 < 4  go left
           ^
      1 < 3  go left
          v
          1   3   4   6   8   10   12   14   15             3 comparisons

    b4 = 2   partner 14

        +-----------------------------------+
        |  1   3   4   6   8   10   12      |  14   15
        +-----------------------------------+
                       ^
                  2 < 6  go left
               ^
          2 < 3  go left
           ^
      2 > 1  go right
            v
          1   2   3   4   6   8   10   12   14   15         3 comparisons

  jacobsthal 11 -> we only have up to b6, so just b6

    b6 = 9   no partner -> the whole line

        +-------------------------------------------------+
        |  1   2   3   4   6   8   10   12   14   15      |
        +-------------------------------------------------+
                               ^
                          9 > 8  go right
                                             ^
                                       9 < 14  go left
                                        ^
                                  9 < 12  go left
                                   ^
                              9 < 10  go left
                                 v
          1   2   3   4   6   8   9   10   12   14   15    4 comparisons

    DONE: 1 2 3 4 6 8 9 10 12 14 15


jacobsthal
-------------

	1 3 5 11 21 43 ... next = jacob + 2 * prevJacob

instead of putting the bs in as b2 b3 b4 b5 ... we go in batches, BACKWARDS inside every batch

    b number:   2   3  |  4   5  |  6   7   8   9   10  11  |  12 ...  21  | ...
                       |         |                          |              |
                <------3  <------5  <-----------------------11  <---------21
                       |         |                          |              |
    order:     b3 b2   |  b5 b4  |  b11 b10 b9 b8 b7 b6     |  b21 ... b12 |

if the last batch isnt full (like above, we only had up to b6) we start from the last b we have and still go backwards

why: binary search on 1, 3, 7, 15 ... (2^n - 1) things takes max n comparisons

    3 things:   [ . . . ]           2 comparisons
    4 things:   [ . . . . ]         3 comparisons  <- 1 more for just 1 extra thing. wasted
    7 things:   [ . . . . . . . ]   3 comparisons  <- same price as 4, so 7 is the sweet spot

with the jacobsthal order every window ends up being 2^n - 1

why backwards: b5 goes first, its window ends at a5. then b4s window ends at a4 which is left of a5
if b5 landed before a4 b4s window grows by 1 but still max 7. if we did b4 first, b4 always lands before a5 and b5s window would be 8 -> 1 comparison wasted


why only search up to the partner?
-------------

    sortedLine:   . . . . . . . [a] . . . .
                  <-----------> 
                  b can only be here, its smaller than its partner a

	in the code: end = where the partner is in sortedLine right now (std::find on partnerOf[k - 2])
	the odd b has no partner. it gets noPartner (= arr.size(), an index that doesnt exist), std::find doesnt find it and gives back sortedLine.end() -> search the whole line
	std::find only looks for an index, it doesnt compare numbers so it doesnt cost a comparison


the binary search
-------------

	binarySearchVector() / binarySearchDeque(). i wrote it myself instead of std::upper_bound so every comparison goes through lessThan() and gets counted

	low = 0, high = end
	while low < high:
		mid = middle
		value < line[mid] ? -> go left   (high = mid)
		else              -> go right  (low = mid + 1)
	low = the spot where b goes in


duplicates
-------------

	nothing special needed. elements are tracked by their index in the container not by their value so 2 equal numbers cant get mixed up

timing
-------------

	the subject says to time the data management too, so the time = filling the container from argv + sorting it
	printing Before is not counted
	std::clock() from <ctime>, on linux CLOCKS_PER_SEC is 1000000 so 1 tick = 1 us
	the first container also pays for the first time istringstream gets used, so with 5 numbers vector can look slower. with 3000 its fair

input
-------------

	only digits per token so "-1" "+3" "abc" "4.2" -> Error
	0 -> Error. the subject says positive integers and 0 is not positive (also "000")
	> INT_MAX -> Error. strtol gives a long so it doesnt overflow
	./PmergeMe 3 5 9 and ./PmergeMe "3 5 9" both work, each argv is split with istringstream like in rpn

how do i know its really ford johnson?
-------------

	ford johnson has a known max number of comparisons for every n: F(n) = sum of ceil(log2(3k / 4)) for k = 1..n
	11 numbers -> 26, 21 numbers -> 66, 3000 numbers -> 30546
	every comparison goes through lessThan() which does _comparisons++. the real program never prints it
	test/comparisons.cpp sorts random numbers lots of times for different sizes up to 3000 and checks the worst never goes over F(n)
	run it from ex02:
		c++ -std=c++98 -Wall -Wextra -Werror test/comparisons.cpp PmergeMe.cpp -o comparisons && ./comparisons
	for 1..21 the worst hits F(n) exactly and its never over
	lots of people do "pair, sort, then binary search everything into the whole thing" -> sorted but NOT ford johnson since it compares too much.


stuff evaluators will probably ask
-------------

"explain the algo"
	pair the numbers up, the bigger one of every pair is a, the smaller b
	sort the as by doing the same thing again on them (recursion)
	now the as are a sorted line. put b1 in front for free
	put the other bs in with binary search, in jacobsthal order, and every b only searches up to its own a
	thats it. its all about doing as few comparisons as possible

"why vector and deque?"
	the subject wants 2 different containers and map + stack are already used in ex00 ex01
	both do the exact same sort, its a race to compare the speed (see the section on top)

"why is vector faster?"
	vector = 1 continuous block of memory, arr[i] goes straight there
	deque  = chunks + a table, arr[i] first has to find the right chunk
	with 5 numbers it can look the other way around bc the first sort also pays for istringstream warming up

"is it 1 array or more?"
	1 real array with the numbers (_vec or _deq). every level of the recursion makes its own small lists:
	sortedLine, waiting, partnerOf. those dont hold numbers, they hold INDEXES into the real array

    index:   0   1   2   3   4   5   6   7   8   9   10
    value:   3   8   4  10   6  12   2  14   1  15   9
             b1  a1  b2  a2  b3  a3  b4  a4  b5  a5  b6

    sortedLine = 0 1 3 5 7 9      (= 3 8 10 12 14 15)
    waiting    = 2 4 6 8 10       (= 4 6 2 1 9)
    partnerOf  = 3 5 7 9 11       (11 = noPartner, b6 has no partner)

	putting a b into the line = moving its index into sortedLine. the numbers only move at the end of the level (result -> arr = result)
	the whole arr is passed down by reference so every level works on the SAME array

"why indexes and not the numbers?"
	at higher levels 1 element is many numbers ([4 10 6 12]). 1 index (of the last = biggest number) is enough to know where the whole element is
	and duplicates cant get mixed up since 2 equal numbers still have different indexes

"why only compare the last number of an element?"
	the elements got built by always putting the bigger one on the right, so the last number is always the biggest of the element. it represents the whole element

"when does the recursion stop?"
	when there are less than 2 elements. nothing to pair anymore (if (elemCount < 2) return;)

"what happens with an odd amount?"
	the element without a pair = odd b. it goes into waiting like a normal b, it just has no partner so it searches the whole line
	numbers that dont even fill a full element at a level = leftovers. they stay at the end and get handled at a lower level where elements are smaller

"why jacobsthal?"
	so that every binary search happens on 1, 3, 7, 15 ... (2^n - 1) elements. thats where binary search wastes nothing. see the jacobsthal section

"isnt this just merge sort + insertion sort?"
	no. merge sort merges 2 sorted halves, we never do that. and insertion sort would put every number in one by one into the whole thing
	here we pair, recurse on the winners, and insert the bs in a special order with a limited search.

"whats the complexity?"
	comparisons: around n log n and as few as possible (thats the whole point)
	but inserting into the middle of a vector/deque moves the stuff behind it, so the moving is O(n^2) worst case
	thats why ford johnson isnt used in real life, its only good if comparing is super expensive
