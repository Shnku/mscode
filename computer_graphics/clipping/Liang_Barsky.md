# Liang–Barsky Line Clipping Algorithm

## Input Data

Window: (50, 50\) to (200, 150). The six lines are exactly those of Assignment No. 5\.

roll = 13 , so a=1, b=3

| Line | From | To |
| ----- | :---: | :---: |
| L1 | (140, 70\) | (185, 130\) |
| L2 | (10, 165\) | (40, 190\) |
| L3 | (20, 125\) | (250, 125\) |
| L4 | (80, 20\) | (80, 180\) |
| L5 | (20, 20\) | (150, 200\) |
| L6 | (40 + a, 20\) | (190 − b, 180\) |

## Analysis of Output

### The view window is defined as

`ViewWindow (Xmin=50, Ymin=50, Xmax=200, Ymax=150)`

### Line 1 Line from (140, 70) to (185, 130)

```txt
(left, right, top, bottom) :: p=[-45, 45, -60, 60], q=[90, 60, 20, 80]
(t_enter, t_exit) = (0, 1)
(t_enter, t_exit) = (0, 1)
(t_enter, t_exit) = (0, 1)
(t_enter, t_exit) = (0, 1)
AFTER CLIPPING:  Line : from (140, 70) to (185, 130)
```

![Line 1](./Line%201_liang_barsky.png)

\newpage

### Line 2 Line from (10, 165) to (40, 190)

```txt
(left, right, top, bottom) :: p=[-30, 30, -25, 25], q=[-40, 190, 115, -15]
p0 < 0 -->CASE: outside to inside; update t_enter to 1.33333
(t_enter, t_exit) = (1.33333, 1)
(t_enter, t_exit) = (1.33333, 1)
(t_enter, t_exit) = (1.33333, 1)
p3 > 0 -->CASE: inside to outside; update t_exit to -0.6
(t_enter, t_exit) = (1.33333, -0.6)
AFTER CLIPPING:  None
```

![Line 2](./Line%202_liang_barsky.png)

### Line 3 Line from (20, 125) to (250, 125)

```txt
(left, right, top, bottom) :: p=[-230, 230, 0, 0], q=[-30, 180, 75, 25]
p0 < 0 -->CASE: outside to inside; update t_enter to 0.130435
(t_enter, t_exit) = (0.130435, 1)
p1 > 0 -->CASE: inside to outside; update t_exit to 0.782609
(t_enter, t_exit) = (0.130435, 0.782609)
p2 = 0  -->CASE: line is parallel to the clipping boundary
q2 = 75 >= 0  -->CASE: line is inside the parallel boundary
(t_enter, t_exit) = (0.130435, 0.782609)
p3 = 0  -->CASE: line is parallel to the clipping boundary
q3 = 25 >= 0  -->CASE: line is inside the parallel boundary
(t_enter, t_exit) = (0.130435, 0.782609)
AFTER CLIPPING:  Line : from (50, 125) to (200, 125)
```

![Line 3](./Line%203_liang_barsky.png)

### Line 4 Line from (80, 20) to (80, 180)

```txt
(left, right, top, bottom) :: p=[0, 0, -160, 160], q=[30, 120, -30, 130]
p0 = 0  -->CASE: line is parallel to the clipping boundary
q0 = 30 >= 0  -->CASE: line is inside the parallel boundary
(t_enter, t_exit) = (0, 1)
p1 = 0  -->CASE: line is parallel to the clipping boundary
q1 = 120 >= 0  -->CASE: line is inside the parallel boundary
(t_enter, t_exit) = (0, 1)
p2 < 0 -->CASE: outside to inside; update t_enter to 0.1875
(t_enter, t_exit) = (0.1875, 1)
p3 > 0 -->CASE: inside to outside; update t_exit to 0.8125
(t_enter, t_exit) = (0.1875, 0.8125)
AFTER CLIPPING:  Line : from (80, 50) to (80, 150)
```

![Line 4](./Line%204_liang_barsky.png)

\newpage

### Line 5 Line from (20, 20) to (150, 200)

```txt
(left, right, top, bottom) :: p=[-130, 130, -180, 180], q=[-30, 180, -30, 130]
p0 < 0 -->CASE: outside to inside; update t_enter to 0.230769
(t_enter, t_exit) = (0.230769, 1)
(t_enter, t_exit) = (0.230769, 1)
(t_enter, t_exit) = (0.230769, 1)
p3 > 0 -->CASE: inside to outside; update t_exit to 0.722222
(t_enter, t_exit) = (0.230769, 0.722222)
AFTER CLIPPING:  Line : from (50, 61.5385) to (113.889, 150)
```

![Line 5](./Line%205_liang_barsky.png)

### Line 6 Line from (41, 20) to (187, 180)

```txt
(left, right, top, bottom) :: p=[-146, 146, -160, 160], q=[-9, 159, -30, 130]
p0 < 0 -->CASE: outside to inside; update t_enter to 0.0616438
(t_enter, t_exit) = (0.0616438, 1)
(t_enter, t_exit) = (0.0616438, 1)
p2 < 0 -->CASE: outside to inside; update t_enter to 0.1875
(t_enter, t_exit) = (0.1875, 1)
p3 > 0 -->CASE: inside to outside; update t_exit to 0.8125
(t_enter, t_exit) = (0.1875, 0.8125)
AFTER CLIPPING:  Line : from (68.375, 50) to (159.625, 150)
```

![Line 6](./Line%206_liang_barsky.png)

## **Questions to Answer**

**1\. For two of the six lines, $p_k$ came out zero for some k. Which lines, what does $p_k$ = 0 tell you about the line,  and what then decides whether it is kept or rejected?**

$p_k$ becomes $0$ for line 3 and line 4.  
They defined that the line is paralel to the boundery line.  
then we have to check the $q$ value, if $q>=0$ line is inside the parallel boundary otherwise the line is completely outside and we reject it.

**2\. In Assignment No. 5, Cohen–Sutherland computed an intersection point for L5 and then discarded it.  Does Liang–Barsky ever compute a point that it later discards? Explain.**

No in liang barsky we calculate the clipped line at the end, respective to perametric value. The parameter values changes  but not any itersection point calculated.

**3\. For your line L6, what fraction of the whole line lies inside the window? Does this fraction depend on a or  on b? Explain why.**

No doesnot depends on a or b at all as a=1 and b=3 i just one and 3 pixel change.

**4\. Liang–Barsky needs no region codes and no repeated loop. Even so, for one kind of line Cohen– Sutherland does less work. Which kind, and why?**

Cohen-Sutherland will did less work for the line which are completely inside or completely outside.  
And in case of intersection it will do less work for top boundery cross edge.
As we start in order TOP,BOTTOM,LEFT,RIGHT; thus it don't need to iterate all.
