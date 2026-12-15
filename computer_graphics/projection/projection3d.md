# Three-Dimensional Projection (Orthographic and Perspective)

## Input Data

The object is a cube of side length 80, standing in front of the projection plane.

- Front face lies at $z = 40$.
- Back face lies at $z = 120$.

### Cube Vertices

```txt
The object Points:
[[-40 -40  40]
 [ 40 -40  40]
 [ 40  40  40]
 [-40  40  40]
 [-40 -40 120]
 [ 40 -40 120]
 [ 40  40 120]
 [-40  40 120]]
```

![Original Cube object.png](<Original Cube object.png>)

**Own Projection Distance**  
last two digits of your roll number. N=13  
The centre of projection lies on the $z$-axis at:
$C = (0, 0, -d)$ where: $d = 50 + N$  
**Example:** A roll number ending in 13 gives: $N = 13$, So, $d = 50 + 13 = 63$  
Write your own $N$ and $d$ at the top of your answer sheet before you begin.

## Projection & Output

Use the following $4 \times 4$ matrices exactly as given, so that everybody's printed output can be compared.

The projection plane is $z = 0$ in both cases.

### Orthographic Projection

```txt
P_ortho_matrix=
[[1 0 0 0]
 [0 1 0 0]
 [0 0 0 0]
 [0 0 0 1]]

Projected Object Points:
[[-40. -40.   0.]
 [ 40. -40.   0.]
 [ 40.  40.   0.]
 [-40.  40.   0.]
 [-40. -40.   0.]
 [ 40. -40.   0.]
 [ 40.  40.   0.]
 [-40.  40.   0.]]

{
    'Width of the projected front face:': np.float64(80.0),
    'Width of the projected back face:': np.float64(80.0),
    'Width Ratio:': np.float64(1.0)
}
```

![Orthogonally projected form.png](<Orthogonally projected form.png>)

### Perspective Projection

```txt
P_prespective_matrix=
[[1.         0.         0.         0.        ]
 [0.         1.         0.         0.        ]
 [0.         0.         1.         0.        ]
 [0.         0.         0.01587302 1.        ]]

Intermediate projection=
[[-40.         -40.          40.           1.63492063]
 [ 40.         -40.          40.           1.63492063]
 [ 40.          40.          40.           1.63492063]
 [-40.          40.          40.           1.63492063]
 [-40.         -40.         120.           2.9047619 ]
 [ 40.         -40.         120.           2.9047619 ]
 [ 40.          40.         120.           2.9047619 ]
 [-40.          40.         120.           2.9047619 ]]
```

After Applying the adjustments fourth coordinate comes out as:
$w = \frac{z}{d} + 1$  
Divide the $x$ and $y$ coordinates by $w$ before plotting anything:
$x' = \frac{x}{w}, \qquad y' = \frac{y}{w}$

```txt
Projected Object Points:
[[-24.46601942 -24.46601942  24.46601942]
 [ 24.46601942 -24.46601942  24.46601942]
 [ 24.46601942  24.46601942  24.46601942]
 [-24.46601942  24.46601942  24.46601942]
 [-13.7704918  -13.7704918   41.31147541]
 [ 13.7704918  -13.7704918   41.31147541]
 [ 13.7704918   13.7704918   41.31147541]
 [-13.7704918   13.7704918   41.31147541]]

{
    'Width of the projected front face:': np.float64(27.54098360655738),
    'Width of the projected back face:': np.float64(48.932038834951456),
    'Width Ratio:': np.float64(0.5628415300546449)
}
```

![Prespective Projected form.png](<Prespective Projected form.png>)

## Questions to Answer

**Q1. In the orthographic projection, the two faces come out exactly on top of each other. Why, and what information about the cube is lost?**

The $depth$ information is lost in this.

**Q2. In the perspective projection, which of the two faces comes out smaller, and why?**

The back face come out smaller as it is on back, more distance , more depth

**Q3. What ratio of back-face width to front-face width did you get? What would it approach if $d$ were made very large, and what would the picture then look like?**

In case of orthographic projection the ratio is $1$  
But in prspective projection ratio is $0.562<1$.  
See the output [Prespective Projected form.png](<Prespective Projected form.png>): here the bottom base is $z=0$(front face) and then $z$ moves up-wards( more depth == more behing).

**Q4. The perspective projection needs a division after the matrix multiplication, but the orthographic one does not. Explain why.**

Because the hemegeneous factor is not 1.  
In homogeneous system $(x,y,z,h)$ we generally consider $h=1$ but after applying the prespective projection the $h$ value(here $w$) is not $1$. So, we have to normalize the coordinates to make $h=1$, thats why we divide by $h$ value.
