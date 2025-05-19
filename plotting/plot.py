import graphviz
from pathlib import Path

EDGE_STYLE = {
    "conc": dict(color="blue", tailport="n", headport="w"),
    "tail": dict(color="red",  tailport="s", headport="w"),
    "feed": dict(color="black", tailport="e", headport="w"),
}

def draw_circuit(vector, *, flows=None, fitness=None, fname="circuit"):
    """Generate a PNG visualisation of a circuit vector.

    Parameters
    ----------
    vector : list[int]
        Circuit specification vector (length 2n+1).
    flows : dict[((int,int), dict)], optional
        Mapping (src_idx, dst_idx) -> {"mass": float, "grade": float, ...}
    fitness : float, optional
        Overall profit or objective value to show in the title.
    fname : str, optional
        Base filename without extension.

    Returns
    -------
    str
        Path to the generated PNG.
    """
    n, feed_dest, pairs = parse_vector(vector)

    g = graphviz.Digraph(format="png")
    g.attr(rankdir="LR")
    g.attr("node", shape="rectangle")

    # Special product nodes
    prod_nodes = {n: "P Product", n+1: "G Product", n+2: "Tailings"}

    # Add unit & outlet nodes
    g.node("Feed")
    for i in range(n):
        g.node(f"Unit {i}")
    for name in prod_nodes.values():
        g.node(name, shape="oval")

    # Feed edge
    _add_edge(g, "Feed", _dst_name(feed_dest, prod_nodes), "feed", flows)

    # Unit edges
    for i, (conc, tails) in enumerate(pairs):
        _add_edge(g, f"Unit {i}", _dst_name(conc, prod_nodes), "conc", flows, src_idx=i, dst_idx=conc)
        _add_edge(g, f"Unit {i}", _dst_name(tails, prod_nodes), "tail", flows, src_idx=i, dst_idx=tails)

    if fitness is not None:
        g.attr(label=f"Fitness = £{fitness:,.2f}", fontsize="20")

    out_path = Path(g.render(filename=fname, cleanup=True))
    return str(out_path)

def _dst_name(idx, prod_nodes):
    return prod_nodes.get(idx, f"Unit {idx}")

def _add_edge(g, src_label, dst_label, kind, flows, *, src_idx=None, dst_idx=None):
    style = EDGE_STYLE[kind]
    label = ""
    if flows and (src_idx, dst_idx) in flows:
        f = flows[(src_idx, dst_idx)]
        label = f'{f["mass"]:.1f} kg/s'
        if "grade" in f:
            label += f'\\n{f["grade"]:.1%}'
    g.edge(src_label, dst_label, label=label, **style)

def parse_vector(vec):
    n = (len(vec)-1)//2
    feed_dest = vec[0]
    pairs = [(vec[1+2*i], vec[2+2*i]) for i in range(n)]
    return n, feed_dest, pairs

