# **Assignment No. 7 — Liang–Barsky Line Clipping Algorithm**

## **Aim**

To implement the Liang–Barsky line clipping algorithm in Python, clipping the same lines as in Assignment No.  5, so that the two methods can be compared.

## **Input Data**

**Your Own Input Line**

The same line as in Assignment No. 5\. Let a = the second-last digit of your roll number, and b = the last digit.  Line L6 : from (40 + a, 20\) to (190 − b, 180\)

For example, a roll number ending in 47 gives a = 4 and b = 7, so L6 runs from (44, 20\) to (183, 180).

Window: (50, 50\) to (200, 150). The six lines are exactly those of Assignment No. 5\.

| Line | From | To |
| ----- | :---: | :---: |
| L1 | (140, 70\) | (185, 130\) |
| L2 | (10, 165\) | (40, 190\) |
| L3 | (20, 125\) | (250, 125\) |
| L4 | (80, 20\) | (80, 180\) |
| L5 | (20, 20\) | (150, 200\) |
| L6 | (40 + a, 20\) | (190 − b, 180\) |

### **The Four Boundary Tests**

Write the line as $P(t) = P₁ + t·D$ for $0 ≤ t ≤ 1$, where $D = (dx, dy)$. Use this numbering of the boundaries  throughout, so that everybody’s output can be compared.

|k|pos|p|q|
|----|----|----|----|  
|$k = 1$ | left,  |  $p = −dx$, |  $q = x₁ − x_{min}$  |
|$k = 2$ |  right, |  $p = +dx$, |  $q = x_{max} − x₁$  |
|$k = 3$ |  bottom,|  $p = −dy$, |  $q = y₁ − y_{min}$  |
|$k = 4$ |  top,   |  $p = +dy$, |  $q = y_{max} − y₁$  |

## **Tasks**

Write ONE Python program (liang_barsky_\<your roll no\>.py) that does the following.

**Task 1 — Compute p and q**

Write a function that takes the two endpoints of a line and returns the four pairs $(pₖ, qₖ)$ in the order given in  the table above.

**Task 2 — Clip the line**

Start with t_enter = 0 and t_exit = 1\. Take the four pairs in turn: where pₖ is not zero, form $qₖ / pₖ$ and use it to  raise t_enter or lower t_exit according to the sign of pₖ. Deal with pₖ = 0 separately. Then decide whether the  line is rejected, and if not, compute the clipped endpoints from the final t values.  
**Task 3 — Print the table**

For each of the six lines print: dx and dy; the four pairs (pₖ, qₖ) and the ratio $qₖ / pₖ$ for each, or the word  “parallel” where pₖ = 0; the final t_enter and t_exit; whether the line was accepted, clipped or rejected; and  the clipped endpoints.

**Task 4 — Draw the figure**

Draw the clipping window as a rectangle, all six input lines as dashed lines, and the surviving portions as thick  solid lines. Use a 1 : 1 aspect ratio and save as a PNG file.

### **Expected Output**

Figure (a) is what your program should draw. Figure (b) is not required; it shows what t means, and may help  you check your values.

![][image1]*L6 is drawn for a roll number ending in 47\. Your L6 will be in a slightly different position.*

## **Questions to Answer**

Answer in your own words, two or three sentences each.

1\. For two of the six lines, pₖ came out zero for some k. Which lines, what does pₖ = 0 tell you about the line,  and what then decides whether it is kept or rejected?

2\. In Assignment No. 5, Cohen–Sutherland computed an intersection point for L5 and then discarded it.  Does Liang–Barsky ever compute a point that it later discards? Explain.

3\. For your line L6, what fraction of the whole line lies inside the window? Does this fraction depend on a or  on b? Explain why.

4\. Liang–Barsky needs no region codes and no repeated loop. Even so, for one kind of line Cohen– Sutherland does less work. Which kind, and why?

### **Instructions**

1\. Write the algorithm yourself, from the steps taught in the theory class. Do not use any ready-made  clipping routine.

2\. Use the same window and lines as Assignment No. 5\. Your clipped endpoints must come out identical to  the ones you got there; if they do not, one of the two programs is wrong.

3\. Test whether pₖ is zero before dividing by it. If you divide first, your program will stop with a division-by zero error on L3 and L4.

4\. A line is rejected when t_enter becomes greater than t_exit. Do not use region codes anywhere in this  program.

5\. Print the t values and the coordinates to four decimal places.

6\. Matplotlib is to be used only to draw the window and the lines you have already computed. Use a 1 : 1  aspect ratio, and if you save the figure into a folder, create that folder first.  

## **Submission**

Submit at the end of today’s session, as one ZIP file named with your roll number: • liang_barsky_\<your roll no\>.py — your program, with comments.
• The PNG figure produced by your program.

• One Word or PDF file with your a and b, the printed table, the figure and your four answers.
