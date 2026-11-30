"""Writes skins/calico.kurocat (original artwork, standard .kurocat format)."""
import json, os

WHITE, ORANGE, BLACK = '#F8F2E7', '#E2924A', '#302A2B'
PINK, DARK_ORANGE = '#EFA9A0', '#BF6F2E'


def blob(space, fill, pts, tension=0.36, alpha=None):
    """Closed smooth curve (Catmull-Rom style handles) through pts."""
    n, anchors = len(pts), []
    for i, (x, y) in enumerate(pts):
        px, py = pts[i - 1]
        nx, ny = pts[(i + 1) % n]
        tx, ty = (nx - px) * tension / 2 * 1.0, (ny - py) * tension / 2 * 1.0
        anchors.append({k: round(v, 2) for k, v in
                        dict(x=x, y=y, inX=x - tx, inY=y - ty, outX=x + tx, outY=y + ty).items()})
    r = {'space': space, 'fill': fill, 'anchors': anchors}
    if alpha is not None:
        r['alpha'] = alpha
    return r


def ear(space, fill):
    return {'space': space, 'fill': fill,
            'anchors': [{'x': -90, 'y': 30}, {'x': 90, 'y': 30}, {'x': 90, 'y': -140}, {'x': -90, 'y': -140}]}


regions = [
    # One orange ear, one black ear (drawn under the pink lining via the outer colour)
    # Head: orange over the cat's left-of-picture eye, black over the other, white blaze between.
    blob('head', ORANGE, [(-7, -52), (-6, -30), (-8, -17), (-8, -6), (-13, 5), (-24, 10),
                          (-36, 7), (-50, 8), (-62, -10), (-52, -52)]),
    blob('head', BLACK, [(5, -52), (7, -32), (12, -20), (10, -10), (15, 0), (24, 6),
                         (33, 2), (41, -2), (50, -4), (62, -18), (50, -54)]),
    # a small orange dab beside the black patch: the classic tortie mix
    blob('head', ORANGE, [(36, -10), (44, -16), (58, -14), (60, 4), (47, 8), (39, 2)]),
    # Body: big black saddle on one flank with an orange patch below it, orange shoulder on the other.
    blob('body', BLACK, [(26, -92), (24, -74), (31, -56), (28, -42), (36, -31), (50, -30), (80, -36), (80, -96)]),
    blob('body', ORANGE, [(37, -35), (30, -24), (33, -8), (41, 4), (58, 10), (80, 4), (80, -38), (54, -33)]),
    blob('body', ORANGE, [(-80, -76), (-44, -72), (-33, -62), (-31, -48), (-37, -37), (-50, -33), (-80, -36)]),
    blob('body', BLACK, [(-80, -20), (-52, -22), (-42, -13), (-40, -1), (-47, 8), (-80, 10)]),
    # Tail: orange root, one uneven black saddle, black tip (palette.tailTip).
    blob('tail', BLACK, [(26, -16), (45, -16), (52, 0), (47, 16), (20, 16), (24, 2)], 0.2),
    blob('tail', BLACK, [(74, -16), (300, -16), (300, 16), (70, 16), (77, 1)], 0.05),
]

marks = [
    # soft tabby ticks inside the orange patch
    {'space': 'head', 'kind': 'stroke', 'color': DARK_ORANGE, 'alpha': 0.55, 'width': 2.6, 'points': [[-13, -33], [-13.5, -27], [-13, -20]]},
    {'space': 'head', 'kind': 'stroke', 'color': DARK_ORANGE, 'alpha': 0.50, 'width': 2.4, 'points': [[-20, -32], [-21, -26], [-20.5, -21]]},
    {'space': 'head', 'kind': 'stroke', 'color': DARK_ORANGE, 'alpha': 0.45, 'width': 2.0, 'points': [[-45, -1], [-38, 2], [-33, 2]]},
    {'space': 'body', 'kind': 'stroke', 'color': DARK_ORANGE, 'alpha': 0.40, 'width': 3.0, 'points': [[60, -18], [48, -17], [40, -14]]},
    {'space': 'body', 'kind': 'stroke', 'color': DARK_ORANGE, 'alpha': 0.40, 'width': 3.0, 'points': [[60, -7], [50, -6], [44, -3]]},
    {'space': 'body', 'kind': 'stroke', 'color': DARK_ORANGE, 'alpha': 0.40, 'width': 3.0, 'points': [[-60, -55], [-47, -55], [-40, -52]]},
]

skin = {
    'formatVersion': 1,
    'name': 'Calico Cat',
    'author': 'KuroCat English build',
    'palette': {
        'body': WHITE, 'belly': WHITE, 'legs': WHITE, 'paws': WHITE, 'hindLeg': WHITE, 'hindPaw': WHITE,
        'pawPads': PINK, 'earOuter': ORANGE, 'earInner': '#F2B8AE', 'nose': '#E58F8A', 'mouth': '#7A5A50',
        'tail': ORANGE, 'tailTip': BLACK, 'stripes': DARK_ORANGE, 'whiskers': '#8D8170C8', 'crease': '#8B817199', 'outline': '#8B766466',
    },
    'partGradients': {
        'leftEar': {'from': ORANGE, 'to': '#D07F36', 'angle': 90, 'stop': 0.5},
        'rightEar': {'from': BLACK, 'to': '#262122', 'angle': 90, 'stop': 0.5},
    },
    'shape': {'build': 'standard', 'pawStagger': 0},
    'headSurface': 'dome',
    'idleLegs': 'chest',
    'regions': regions,
    'marks': marks,
}
out = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'skins')
os.makedirs(out, exist_ok=True)
with open(os.path.join(out, 'calico.kurocat'), 'w', encoding='utf-8', newline='\n') as f:
    json.dump(skin, f, indent=1)
print('wrote', os.path.join(out, 'calico.kurocat'))
