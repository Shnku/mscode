# /// script
# requires-python = ">=3.14"
# dependencies = [
#     "marimo>=0.23.11",
#     "matplotlib>=3.11.2",
# ]
# ///

import marimo

__generated_with = "0.25.2"
app = marimo.App()


@app.cell
def _():
    import matplotlib.pyplot as plt

    return (plt,)


@app.cell
def _():
    class Point:
        def __init__(self, x, y):
            self.x = x
            self.y = y

        def __repr__(self):
            return f"({self.x:g}, {self.y:g})"


    class Line:
        def __init__(self, start: Point, end: Point):
            self.start = start
            self.end = end

        def __repr__(self):
            return f"Line : from {self.start} to {self.end}"


    class ViewWindow:
        def __init__(self, lower, higher):
            self.Xmin, self.Ymin = lower
            self.Xmax, self.Ymax = higher

        def __repr__(self):
            return f"ViewWindow (Xmin={self.Xmin}, Ymin={self.Ymin}, Xmax={self.Xmax}, Ymax={self.Ymax})"

    return Line, Point, ViewWindow


@app.cell
def _(plt):
    def plot_line_and_window(window, line, clipline=None, name="figure", save=False):
        fig, axes = plt.subplots(1, 2, figsize=(10, 4))
        fig.suptitle(name)
        plt.axis("equal")

        for ax, ln, title in [
            (axes[0], line, "Original Line view"),
            (axes[1], clipline, "Clipped with liang_barsky"),
        ]:
            ax.set_aspect("equal")
            ax.set_title(title)
            ax.fill(
                [window.Xmin, window.Xmin, window.Xmax, window.Xmax, window.Xmin],
                [window.Ymin, window.Ymax, window.Ymax, window.Ymin, window.Ymin],
                color="orange",
                alpha=0.3,
            )
            if ln is not None:
                ax.plot([ln.start.x, ln.end.x], [ln.start.y, ln.end.y])
        if save:
            plt.savefig(f"{name}_liang_barsky.png")
        return fig

    return (plot_line_and_window,)


@app.cell
def _(Line, Point, ViewWindow):
    def calc_p_q(start: Point, end: Point, max: Point, min: Point):
        dx, dy = end.x - start.x, end.y - start.y
        p = [-dx, dx, -dy, dy]
        q = [start.x - min.x, max.x - start.x, start.y - min.y, max.y - start.y]

        return p, q


    def check_inside_outside(pk, qk, i, t_enter, t_exit):
        if pk == 0:
            print(f"p{i} = 0  -->CASE: line is parallel to the clipping boundary")
            if qk < 0:  # pk = 0 and qk < 0
                print(f"q{i} = {qk} < 0  -->CASE: line is completely outside; reject it")
                return None
            else:  # pk = 0 and qk >= 0
                print(f"q{i} = {qk} >= 0  -->CASE: line is inside the parallel boundary")
                return t_enter, t_exit
        else:
            t = qk / pk
            if pk < 0:  # pk < 0
                if t > t_enter:
                    t_enter = t
                    print(
                        f"p{i} < 0 -->CASE: outside to inside; update t_enter to {t_enter:g}"
                    )
            else:  # pk > 0
                if t < t_exit:
                    t_exit = t
                    print(
                        f"p{i} > 0 -->CASE: inside to outside; update t_exit to {t_exit:g}"
                    )

        return t_enter, t_exit


    def get_clipping(line: Line, t_enter, t_exit):
        if t_enter > t_exit:
            return

        dx, dy = line.end.x - line.start.x, line.end.y - line.start.y
        x1_clip = line.start.x + t_enter * dx
        y1_clip = line.start.y + t_enter * dy
        x2_clip = line.start.x + t_exit * dx
        y2_clip = line.start.y + t_exit * dy

        return Line(Point(x1_clip, y1_clip), Point(x2_clip, y2_clip))


    def liang_barsky(line: Line, clipwindow: ViewWindow):
        max_pt = Point(clipwindow.Xmax, clipwindow.Ymax)
        min_pt = Point(clipwindow.Xmin, clipwindow.Ymin)
        p, q = calc_p_q(line.start, line.end, max_pt, min_pt)
        print(f"(left, right, top, bottom) :: p={p}, q={q}")

        t_enter, t_exit = 0, 1

        for idx, (pi, qi) in enumerate(zip(p, q)):
            result = check_inside_outside(pi, qi, idx, t_enter, t_exit)
            print(f"(t_enter, t_exit) = ({result[0]:g}, {result[1]:g})")

            if result is None:
                print("Line is discarted")
                return None  # Discard line
            t_enter, t_exit = result

        return get_clipping(line, t_enter, t_exit)


    return (liang_barsky,)


@app.cell
def _(Line, Point, ViewWindow, liang_barsky, plot_line_and_window):
    if __name__ == "__main__":
        view = ViewWindow((50, 50), (200, 150))

        lines = {
            "Line 1": Line(Point(140, 70), Point(185, 130)),
            "Line 2": Line(Point(10, 165), Point(40, 190)),
            "Line 3": Line(Point(20, 125), Point(250, 125)),
            "Line 4": Line(Point(80, 20), Point(80, 180)),
            "Line 5": Line(Point(20, 20), Point(150, 200)),
            # roll = 13 so a=1,b=3 => Line L6 : from (40 + a, 20) to (190 − b, 180)
            "Line 6": Line(Point(40 + 1, 20), Point(190 - 3, 180)),
        }

        print(view)
        figures = []
        for name, line in lines.items():
            print("\n", name, line, "\n")
            clipped_line = liang_barsky(line, view)
            if clipped_line is None:
                figures.append(
                    plot_line_and_window(view, line, clipline=None, name=name, save=True)
                )
            else:
                figures.append(
                    plot_line_and_window(view, line, clipped_line, name=name, save=True)
                )
            print("AFTER CLIPPING: ", clipped_line)
    return (figures,)


@app.cell
def _(figures):
    figures
    return


@app.cell
def _():
    return


if __name__ == "__main__":
    app.run()
