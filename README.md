# Competitive Programming Library

Core snippets, data structures and algorithms in C++, written to be copied into a contest file and printed into a reference sheet.

**Team reference:** [`Reference 2024 For ECPC.pdf`](Reference%202024%20For%20ECPC.pdf) — the printable 60-page reference written by team **NoRiskNoFun** (Yousry Essam, Mariam Adel, Mohamed Yahia) for ECPC 2024.

**Browse it as a site:** <https://yousryessam.github.io/Competitive-programming-library/> — instant search, one page per snippet with its code and a copy button, the complexity its comments state, and the page it is printed on in the PDF.

## Contents

| Category | Snippets | Printed on PDF pages |
| --- | --: | -- |
| Template | 1 | 5 |
| Math | 21 | 6–15 |
| Data Structures | 5 | 16–20 |
| Graphs | 14 | 21–34 |
| Bits | 1 | 35 |
| Dynamic Programming | 6 | 38–41 |
| Geometry | 3 | 42–43 |
| Strings | 2 | 45–46 |
| Miscellaneous | 19 | 47–60 |
| **Total** | **72** | 5–60 |

## Index

Every snippet in the library, by category, with the complexity its comments state and the page it is printed on in the reference PDF (`—` means the comments state no complexity, or the snippet is not in the PDF).

| Snippet | Category | Complexity | PDF |
| --- | --- | --- | --: |
| [Template](Template/Template.cpp) | Template | — | 5 |
| [Equations](Math/Equations.txt) | Math | — | 6 |
| [GCD](Math/GCD.cpp) | Math | — | 6 |
| [optimized Round Ceil](Math/optimized%20Round%20Ceil.cpp) | Math | — | 6 |
| [Fast Power](Math/Fast%20Power.cpp) | Math | O(log(N)) | 7 |
| [Is Prime](Math/Is%20Prime.cpp) | Math | O(sqrt(N)) | 7 |
| [sum Power](Math/sum%20Power.cpp) | Math | O(log(N)) | 7 |
| [Fast Prime Factorization](Math/Fast%20Prime%20Factorization.cpp) | Math | — | 8 |
| [LinearSieve](Math/LinearSieve.cpp) | Math | — | 8 |
| [Cout Divisors of N Fast](Math/Cout%20Divisors%20of%20N%20Fast.cpp) | Math | — | 9 |
| [Divisors Of N](Math/Divisors%20Of%20N.cpp) | Math | — | 9 |
| [Generate All Divisors From 1 to N](Math/Generate%20All%20Divisors%20From%201%20to%20N.cpp) | Math | — | 10 |
| [Generate Prime divisors from 1 to N](Math/Generate%20Prime%20divisors%20from%201%20to%20N.cpp) | Math | — | 10 |
| [Get Sorted Devisors](Math/Get%20Sorted%20Devisors.cpp) | Math | O(sqrt(n)) | 10 |
| [Big Sum and Multiply and Divisibility](Math/Big%20Sum%20and%20Multiply%20and%20Divisibility.cpp) | Math | O(N) | 11 |
| [NCR](Math/NCR.cpp) | Math | — | 13 |
| [NCR pre Calac](Math/NCR%20pre%20Calac.cpp) | Math | — | 13 |
| [NPR](Math/NPR.cpp) | Math | — | 13 |
| [Extended Euclidean GCD](Math/Extended%20Euclidean%20GCD.cpp) | Math | — | 14 |
| [Mod Inverse](Math/Mod%20Inverse.cpp) | Math | — | 14 |
| [Mod Inverse2](Math/Mod%20Inverse2.cpp) | Math | — | 14 |
| [Quadratic Equation](Math/Quadratic%20Equation.cpp) | Math | — | 15 |
| [Ordered Map](Data%20Structures/Ordered%20Map.cpp) | Data Structures | — | 16 |
| [Ordered Set](Data%20Structures/Ordered%20Set.cpp) | Data Structures | O(log(n)) | 16 |
| [Segment Tree Lazy](Data%20Structures/Segment%20Tree%20Lazy.cpp) | Data Structures | — | 17 |
| [MCS Segment Tree](Data%20Structures/MCS%20Segment%20Tree.cpp) | Data Structures | — | 18 |
| [sparse table](Data%20Structures/sparse%20table.cpp) | Data Structures | O(1) | 20 |
| [DSU](Graphs/Graph%20Data%20structures/DSU.cpp) | Graphs | — | 21 |
| [DSU (Struct)](Graphs/Graph%20Data%20structures/DSU%20%28Struct%29.cpp) | Graphs | — | 21 |
| [DSU at Groups](Graphs/Graph%20Data%20structures/DSU%20at%20Groups.cpp) <sub>(does not compile yet)</sub> | Graphs | — | 22 |
| [Dijkstra](Graphs/Shortest%20Path%20Algorithms/Dijkstra.cpp) | Graphs | — | 23 |
| [Dijkstra with struct](Graphs/Shortest%20Path%20Algorithms/Dijkstra%20with%20struct.cpp) | Graphs | — | 24 |
| [Dijkstra2D](Graphs/Shortest%20Path%20Algorithms/Dijkstra2D.cpp) | Graphs | — | 25 |
| [Bellman (negative cycles)](Graphs/Shortest%20Path%20Algorithms/Bellman%20%28negative%20cycles%29.cpp) <sub>(does not compile yet)</sub> | Graphs | — | 26 |
| [Bellman (find SP & return it)](Graphs/Shortest%20Path%20Algorithms/Bellman%20%28find%20SP%20&%20return%20it%29.cpp) <sub>(does not compile yet)</sub> | Graphs | — | 27 |
| [Floyd](Graphs/Shortest%20Path%20Algorithms/Floyd.cpp) <sub>(does not compile yet)</sub> | Graphs | — | 28 |
| [Topological Sort](Graphs/Miscellaneous%20Graphs/Topological%20Sort.cpp) <sub>(does not compile yet)</sub> | Graphs | — | 30 |
| [BFS 01](Graphs/Miscellaneous%20Graphs/BFS%2001.cpp) | Graphs | — | 31 |
| [Longest Path in tree](Graphs/Miscellaneous%20Graphs/Longest%20Path%20in%20tree.cpp) <sub>(does not compile yet)</sub> | Graphs | O(2*n) | 32 |
| [Minimum Spanning Tree (MST)](Graphs/Miscellaneous%20Graphs/Minimum%20Spanning%20Tree%20%28MST%29.cpp) | Graphs | — | 33 |
| [Tarjan](Graphs/Miscellaneous%20Graphs/Tarjan.cpp) <sub>(does not compile yet)</sub> | Graphs | — | 34 |
| [Bits](Bits/Bits.cpp) | Bits | — | 35 |
| [Digits](Dynamic%20Programming/Digits.cpp) | Dynamic Programming | — | 38 |
| [Knapsack2](Dynamic%20Programming/Knapsack2.cpp) | Dynamic Programming | — | 39 |
| [Buliding](Dynamic%20Programming/Buliding.cpp) | Dynamic Programming | — | 40 |
| [Longest Plandrom sub-sequence with Build](Dynamic%20Programming/Longest%20Plandrom%20sub-sequence%20with%20Build.cpp) | Dynamic Programming | — | 40 |
| [LPS lexicographically](Dynamic%20Programming/LPS%20lexicographically.cpp) | Dynamic Programming | — | 41 |
| [Nested](Dynamic%20Programming/Nested.cpp) <sub>(does not compile yet)</sub> | Dynamic Programming | — | — |
| [Geometry Notes](Geometry/Geometry%20Notes.txt) | Geometry | — | 42 |
| [General Geometry](Geometry/General%20Geometry.cpp) <sub>(does not compile yet)</sub> | Geometry | — | 43 |
| [Geometry 2D](Geometry/Geometry%202D.cpp) | Geometry | — | 43 |
| [Hashing](Strings/Hashing.cpp) | Strings | — | 45 |
| [Z-Function](Strings/Z-Function.cpp) | Strings | — | 46 |
| [UsefulFacts](Miscellaneous/UsefulFacts.txt) | Miscellaneous | — | 47 |
| [AllSubArraySum](Miscellaneous/AllSubArraySum.cpp) | Miscellaneous | O(N) | 48 |
| [Coordinate Copmression](Miscellaneous/Coordinate%20Copmression.cpp) | Miscellaneous | — | 48 |
| [Big Int](Miscellaneous/Big%20Int.cpp) | Miscellaneous | — | 49 |
| [LIS (N-log(N))](Miscellaneous/LIS%20%28N-log%28N%29%29.cpp) | Miscellaneous | — | 51 |
| [Max Histogram Area](Miscellaneous/Max%20Histogram%20Area.cpp) | Miscellaneous | — | 53 |
| [Trailing Zeros Of Factorial N](Miscellaneous/Trailing%20Zeros%20Of%20Factorial%20N.cpp) | Miscellaneous | — | 53 |
| [Meet in the midel](Miscellaneous/Meet%20in%20the%20midel.cpp) | Miscellaneous | — | 54 |
| [Max Sum of subarray](Miscellaneous/Max%20Sum%20of%20subarray.cpp) | Miscellaneous | — | 55 |
| [Negative Base Converter](Miscellaneous/Negative%20Base%20Converter.cpp) | Miscellaneous | — | 55 |
| [Next Greater Element](Miscellaneous/Next%20Greater%20Element.cpp) | Miscellaneous | — | 56 |
| [Number systems conversions](Miscellaneous/Number%20systems%20conversions.cpp) | Miscellaneous | — | 56 |
| [Pascal's Triangle](Miscellaneous/Pascal's%20Triangle.cpp) | Miscellaneous | — | 57 |
| [Prefix Sum 2D](Miscellaneous/Prefix%20Sum%202D.cpp) | Miscellaneous | — | 57 |
| [Rotate Matrix right](Miscellaneous/Rotate%20Matrix%20right.cpp) | Miscellaneous | — | 58 |
| [Sum all Divisors in rang 1 to X](Miscellaneous/Sum%20all%20Divisors%20in%20rang%201%20to%20X.cpp) | Miscellaneous | O(sqrt(N)) | 58 |
| [Th-Number Does not have Digit X](Miscellaneous/Th-Number%20Does%20not%20have%20Digit%20X.cpp) | Miscellaneous | — | 58 |
| [Sum all XOR sub arrays](Miscellaneous/Sum%20all%20XOR%20sub%20arrays.cpp) | Miscellaneous | — | 59 |
| [Ternary Search](Miscellaneous/Ternary%20Search.cpp) | Miscellaneous | — | 60 |

## The site

The pages at <https://yousryessam.github.io/Competitive-programming-library/> are generated from these files, not written by hand:

- `tools/build.mjs` parses every snippet and writes the pages, the search index and `data/index.json` (category, file, functions, complexity, PDF page and the code itself) into `_site/`.
- `site/style.css` and `site/app.js` are the whole front end: no framework, no backend, no tracking.
- `.github/workflows/deploy.yml` runs the generator on every push to `main` and deploys `_site/` to GitHub Pages. It also builds (without deploying) on pull requests.

Run it locally with Node 20 or newer and no dependencies:

```bash
node tools/build.mjs        # writes _site/
```

## Sources and credits

- The snippets were written and collected by [Yousry Essam](https://github.com/YousryEssam) while preparing the team reference; the files in this repository are the source of truth, and the site is an index of them.
- The ECPC 2024 reference PDF is team work by **NoRiskNoFun**: Yousry Essam, Mariam Adel and Mohamed Yahia. It is included unchanged.
- If a snippet follows a well-known public template whose author should be credited, open an issue and the credit will be added here.

## Checking the snippets

Some snippets were broken when this repository was published. Every snippet is compiled with `g++ -std=c++17 -fsyntax-only` by the compile check in `verify/`, and the site marks any snippet that still fails to compile instead of presenting it as verified. `node tools/check-snippets.mjs` re-runs the same syntax-only check and updates `tools/site-data.json`, which is where the site's compile status comes from.

## Licence

Released under the MIT Licence — see [LICENSE](LICENSE).

## Elsewhere

[Codeforces](https://codeforces.com/profile/Yousry_Essam) · [HackerRank](https://www.hackerrank.com/profile/Yousry_Essam) · [AtCoder](https://atcoder.jp/users/Yousry_Essam) · [LeetCode](https://leetcode.com/u/Yousry_Essam) · [VJudge](https://vjudge.net/user/yousry21)
