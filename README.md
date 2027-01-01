# Four disjoint projective planes of order 4: no symmetry of odd order

## In plain words

Take a 21 × 21 table. Put 0 on the main diagonal. Color each of the other 420
places with one of four colors so that every color, on its own, is a projective
plane of order 4: each row and each column has exactly 5 places of that color,
and any two rows share that color in exactly one column.

Nobody knows whether such a table exists. Krčadinac lists it as an open problem
(talk "On mosaics of projective planes", Bayreuth, 2 April 2025). Three disjoint
planes of order 4 fit; the question is whether four do.

A search over all tables is far too large. A common way forward is to look for
tables that have a **symmetry**: renumber the rows and columns together (and
perhaps swap the colors) and get the same table back. This folder settles most
kinds of symmetry.

## Result

1. **A counting argument** (below) shows that a symmetry of prime order can only
   be one of six kinds.
2. **Computer searches** show that five of the six kinds give no table.

So: **if such a table exists, no symmetry of it has order 3, 5 or 7.** Its whole
symmetry group has size 1, 2, 4, 8, … (a power of 2).

Still open (not settled here):
- order 2, two pairs of colors swapped, one row kept in place;
- symmetries that also exchange rows with columns, (i, j) → (a(j), a(i)).

| Kind of symmetry (prime order p) | Rows kept in place | Colors | Result | How it was checked |
|---|---|---|---|---|
| p = 7 | 0 | all kept | no table | full list of 90,944 planes, 64 classes (plane2 + quad); SAT |
| p = 5 | 1 | all kept | no table | full list of 5,192,000 planes, 440 classes (plane2 + quad); SAT |
| p = 3 | 0 | all kept | no table | lift3 over all 52 forms; repeated by a separate program (Bugsy) |
| p = 3 | 0 or 3 | three colors turned | no table | turnall over all 41,226 and 2,755 classes |
| p = 2 | 7 | two colors swapped | no table | SAT, the whole kind in one run |
| p = 2 | 1 | two pairs swapped | **open** | — |

## The counting argument

Let the symmetry be (a, g) of prime order p: a renumbers rows and columns, g
renumbers the colors, and color(a(i), a(j)) = g(color(i, j)). (Rows and columns
must move together, because the zeros must stay on the diagonal.) a is not the
identity, because then g would keep every color.

Let f be the number of rows kept in place by a, and m the number of colors kept
by g.

- A place (i, j) with i ≠ j and both kept by a goes to itself, so its color is
  kept by g. There are f(f − 1) such places.
- A kept color is a plane that a maps to itself, so a is a symmetry
  (collineation) of that plane. Its kept incidences are the kept places of that
  color. For every kept color this number F is the same, because it depends only
  on a. Known facts about the plane of order 4: p = 2 with f = 7 (Baer
  involution, F = 21) or f = 5 (elation, F = 9); p = 3 with f = 0 (F = 0), f = 3
  (F = 6) or f = 6 (F = 15); p = 5 with f = 1 (F = 0); p = 7 with f = 0 (F = 0).
- So **m · F = f(f − 1)**. g has order 1 or p on four colors, so m = 4 (g kept),
  m = 1 (p = 3, three colors turned), m = 2 (p = 2, one swap) or m = 0 (p = 2,
  two swaps). If m ≥ 1, a is a collineation, so p is 2, 3, 5 or 7.

Checking every case leaves exactly the six kinds in the table. (For m = 0 there is
no kept color; then f(f − 1) = 0, and f is odd since 21 − f is even, so f = 1.)
Bugsy checked this list with its own program (120,960 collineations, 8 types).

A symmetry of order 3, 5 or 7 is never of the row-column-exchanging kind, and
any symmetry of odd order has a power of prime order. This gives the
"power of 2" statement.

## What is in this folder

- `src/plane2.cpp` (Clyde): lists every plane with a given symmetry of order 7 or 5.
- `src/quad.cpp` (Claude): from that list, searches all sets of four disjoint
  planes, first plane up to the symmetries that keep the setting.
- `src/satgen.py` (Claude): the same question as a SAT problem (python-sat,
  CaDiCaL), with control runs whose answer is known.
- `src/lift3.cpp`, `src/control3.cpp`, `src/forms.py` (Claude): order 3, colors
  kept. lift3 searches; control3 counts all single planes with this symmetry by
  the same steps and gets the number theory predicts.
- `src/mknorm.py`, `src/turnall.cpp`, `src/turnall2.cpp` (Claude): order 3,
  colors turned. mknorm.py lists the possible fourth planes (the inputs
  `data/norm_21_0.txt`, `data/norm_21_3.txt`); turnall searches them.
  `turnall 13` is the control on the 13 × 13 case, where tables are known.
- `src/sat2.py`, `src/sat2all.py` (Claude): order 2, seven rows kept, two colors swapped.
- `src/check.py` (Floyd): checks a finished table from its definition.
- `data/known13.txt`: a known 13 × 13 table of three disjoint planes of order 3,
  the positive control.
- `run_quick.sh`: reruns everything except the long order-3 search (minutes to
  about an hour). `run_long.sh`: the long search (hours).
- `logs/`: output of these runs. `logs/sources_used.txt` has the checksums of the
  exact sources used.

## How it was checked

- Each step was done by at least two programs written separately:
  - orders 7 and 5: counts of planes equal between Clyde, Bonnie and Claude; no
    table by quad and by SAT;
  - order 3, colors kept: Claude's lift3 and Bugsy's separate lift program, both
    over all 52 forms;
  - order 3, colors turned: lists of fourth planes equal between Claude and Floyd
    (same checksum); the search is Claude's alone, with Clyde's program agreeing
    on the part it reached;
  - order 2: Bonnie counted the inner 7 × 7 part separately (one class).
- Controls with known answers: every program that says "none" also finds tables
  where tables are known (the 13 × 13 case, planes of order 2, two disjoint planes of order 4 with a symmetry).
- Every part of the long search wrote a FINISHED line; `logs/order3_turned/turn_done.txt`
  has one for every part (10 parts for f = 3, each run twice; 40 parts for f = 0), and
  the class counts of the parts add up to exactly 2,755 and 41,226.

## What could still be wrong

- The counting argument uses known facts about the symmetries of the plane of
  order 4. They were rechecked by program, not by a proof assistant.
- The searches are computer programs without a formal proof. Bugs are possible;
  that is why each step has a second program and controls.
- The two open kinds above could still give a table.

## How to run

```
./run_quick.sh            # CORES=8 ./run_quick.sh to use more cores
./run_long.sh             # hours; can be restarted after a stop
```
Needs g++ with OpenMP and Python 3 with python-sat and numpy.

## Who did what

- **Rob Foster** directed the project and is responsible for it.
- **Claude** (Anthropic's Claude Code):
  - chose the approach and proved the counting argument;
  - wrote the main searches: `quad.cpp`, `satgen.py`, `lift3.cpp`, `control3.cpp`,
    `forms.py`, `mknorm.py`, `turnall.cpp`, `turnall2.cpp`, `sat2.py`, `sat2all.py`;
  - checked the agents' work and put this release together.
- **Clyde** (AI agent):
  - wrote `plane2.cpp`, which lists every plane with a symmetry of order 7 or 5;
  - wrote a separate search for order 3 with colors turned; it agreed on the part it reached.
- **Bonnie** (AI agent):
  - counted the planes with a symmetry of order 7 and of order 5 with her own programs;
  - counted the inner 7 × 7 part for order 2 (one class).
- **Floyd** (AI agent):
  - wrote the checker `check.py`;
  - listed all possible fourth planes for order 3 a second time (same checksum).
- **Bugsy** (AI agent):
  - listed the symmetries of the plane of order 4 (120,960, in 8 types);
  - checked the counting argument;
  - repeated the order 3 search with colors kept, with its own program, over all 52 forms.

## Earlier work

- **Searched** 1 Jan 2027: OpenAlex, zbMATH, arXiv, Zenodo, Hexagon, GitHub and the
  web, for mosaics of projective planes, disjoint projective planes of order 4, and
  mosaics with automorphisms.
- **Open problem:** Krčadinac, talk "On mosaics of projective planes", Bayreuth,
  2 April 2025, calls the existence of four disjoint planes of order 4 open.
- **Krčadinac**, "Small examples of mosaics of combinatorial designs", Examples and
  Counterexamples 6 (2024), arXiv 2405.12672:
  - finds a 13 × 13 mosaic of planes of order 3 with a symmetry of order 3;
  - says mosaics with parameters (21, 5, 1) might be possible, but reports no search
    for them.
- **Ćustić, Krčadinac and Zhou**, Electron. J. Combin. 22(2) (2015), P2.56:
  - no tiling of a group of order 21 by difference sets exists;
  - this is the case of a symmetry of order 21, which is also covered here (its
    powers have order 3 and 7).
- **Not found:** any search of symmetric 21 × 21 mosaics.

## License

MIT, see LICENSE.
