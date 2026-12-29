"""Carcasa de Pupi. Unidades en milímetros. Requiere numpy y manifold3d."""

from base64 import b64encode
from dataclasses import dataclass
from itertools import combinations, product
from json import dumps
from math import cos, pi, sin
from pathlib import Path
from re import DOTALL, subn
from struct import pack

import numpy as np
from manifold3d import CrossSection, Error, JoinType, Manifold, OpType


@dataclass(frozen=True)
class Dimensions:
    width: float = 90
    height: float = 80
    depth: float = 44
    corner: float = 15
    wall: float = 2.4
    back_floor: float = 2.4
    front_plate: float = 2.8
    rim_clearance: float = 0.35  # por lado
    screws_xy: tuple = (35, 30)

    tft_xy: tuple = (0, 13)
    tft_pcb: tuple = (56, 34)
    tft_mount_span: tuple = (50, 28)
    tft_standoff: float = 4.0
    tft_depth_behind_mount: float = 4.0
    display_xy: tuple = (0, 13)  # alinear al área activa, que puede estar descentrada en el PCB
    display_window: tuple = (36.2, 29.2)

    encoder_xy: tuple = (20, -18.5)
    encoder_hole: float = 7.4
    encoder_panel: float = 1.8  # espesor bajo la arandela y la tuerca
    encoder_pcb: tuple = (20, 26)
    encoder_pcb_dy: float = -3.5  # placa orientada con los pines hacia abajo
    encoder_depth: float = 13.5  # incluye terminales, desde la cara interior
    back_xy: tuple = (-22, -19.5)
    back_hole: float = 7.2
    back_body: tuple = (12, 10)

    perf_size: tuple = (70, 50, 1.6)
    perf_floor_gap: float = 15.5
    clamp_x: float = 22
    clamp_edge_offset: float = 3.5

    esp_size: tuple = (55, 29)
    esp_xy: tuple = (-14, 7)
    esp_depth_above_mount: float = 12.0
    esp_usb_y_offset: float = 0
    esp_usb_above_pcb: float = 6.5

    charger_size: tuple = (26, 19)
    charger_xy: tuple = (29.5, 13)
    charger_depth_above_mount: float = 7.0
    charger_usb_y_offset: float = 0
    charger_usb_above_pcb: float = 5.0
    boost_xy: tuple = (24, -8)
    boost_size: tuple = (18, 13, 7)
    switch_yz: tuple = (-17.5, 19)
    switch_body: tuple = (7, 14, 6)
    switch_slot: tuple = (9, 3.8)

    battery_size: tuple = (50, 36, 8)  # máximo de diseño, sin cable
    battery_clearance: float = 1.0  # por lado
    battery_pad: float = 0.5
    battery_top_clearance: float = 1.1
    separator_thickness: float = 1.6

    @property
    def floor(self):
        return self.depth - self.back_floor

    @property
    def perf_back(self):
        return self.floor - self.perf_floor_gap

    @property
    def perf_front(self):
        return self.perf_back - self.perf_size[2]

    @property
    def battery_back(self):
        return self.floor - self.battery_pad

    @property
    def separator_back(self):
        return self.battery_back - self.battery_size[2] - self.battery_top_clearance

    @property
    def separator_front(self):
        return self.separator_back - self.separator_thickness


D = Dimensions()
EPS = 0.02


def rounded_profile(width, height, radius):
    center = CrossSection.square((width - 2 * radius, height - 2 * radius), True)
    return center.offset(radius, JoinType.Round, 2.0, 64)


def solid(profile, start, end):
    return profile.extrude(end - start).translate((0, 0, start))


def tapered(first, last, start, end):
    return Manifold.batch_hull(
        [solid(first, start, start + EPS), solid(last, end - EPS, end)]
    )


def tube(x, y, diameter, start, end):
    return Manifold.cylinder(end - start, diameter / 2, -1.0, 48).translate((x, y, start))


def screw_centers(d):
    return product((-d.screws_xy[0], d.screws_xy[0]), (-d.screws_xy[1], d.screws_xy[1]))


def clamp_centers(d):
    return product((-d.clamp_x, d.clamp_x), (-1, 1))


def separator_screw_y(d):
    return d.battery_size[1] / 2 + d.battery_clearance + 2.5


def tft_centers(d):
    for dx, dy in product((-0.5, 0.5), repeat=2):
        yield d.tft_xy[0] + dx * d.tft_mount_span[0], d.tft_xy[1] + dy * d.tft_mount_span[1]


def heart():
    # Contorno clásico escalado para una marca hundida de unos 6 mm.
    outline = []
    for index in reversed(range(80)):
        a = 2 * pi * index / 80
        x = 16 * sin(a) ** 3
        y = 13 * cos(a) - 5 * cos(2 * a) - 2 * cos(3 * a) - cos(4 * a)
        outline.append((x * 0.19, -33 + (y + 3) * 0.19))
    return CrossSection([outline])


def make_front(d):
    outer = rounded_profile(d.width, d.height, d.corner)
    front = tapered(outer.offset(-1.1), outer, 0, 1.1)
    front += solid(outer, 1.1 - EPS, d.front_plate)

    rim = outer.offset(-(d.wall + d.rim_clearance))
    rim_inside = rim.offset(-1.25)
    front += solid(rim - rim_inside, d.front_plate - EPS, d.front_plate + 2.0)

    window = rounded_profile(*d.display_window, 0.65).translate(d.display_xy)
    window_cut = tapered(window.offset(1.1), window, -EPS, 1.1)
    window_cut += solid(window, 1.1 - EPS, d.front_plate + EPS)
    front -= window_cut

    front -= tube(*d.encoder_xy, d.encoder_hole, -EPS, d.front_plate + EPS)
    front -= tube(*d.encoder_xy, 13.4, d.encoder_panel, d.front_plate + EPS)
    front -= tube(*d.back_xy, d.back_hole, -EPS, d.front_plate + EPS)
    front -= solid(heart(), -EPS, 0.45)

    for x, y in screw_centers(d):
        front -= tube(x, y, 2.9, -EPS, d.front_plate + EPS)
        front -= tube(x, y, 5.3, -EPS, 1.3)

    tft_top = d.front_plate + d.tft_standoff
    for x, y in tft_centers(d):
        front += tube(x, y, 5.4, d.front_plate - EPS, tft_top)
        front -= tube(x, y, 1.65, d.front_plate + 0.55, tft_top + EPS)

    return front


def wall_opening(x, y, z, width, height, wall):
    aperture = rounded_profile(height, width, 1.0)
    return aperture.extrude(wall + 2).rotate((0, 90, 0)).translate((x, y, z))


def pcb_supports(d):
    supports = []
    for x, side in clamp_centers(d):
        edge = d.perf_size[1] / 2
        y = side * (edge + d.clamp_edge_offset)
        ledge = rounded_profile(7, 8.6, 1).translate((x, side * (edge + 2.1)))
        post = tube(x, y, 6.6, d.perf_front, d.floor + EPS)
        post += solid(ledge, d.perf_back, d.floor + EPS)
        post -= tube(x, y, 2.0, d.perf_front - EPS, d.perf_front + 6.5)
        supports.append(post)
    return Manifold.batch_boolean(supports, OpType.Add)


def make_pcb_clip():
    outline = rounded_profile(7.4, 9.0, 1.4).translate((0, -0.9))
    return solid(outline, 0, 2.4) - tube(0, 0, 2.8, -EPS, 2.4 + EPS)


def battery_guides(d):
    half_width = d.battery_size[0] / 2 + d.battery_clearance
    half_height = d.battery_size[1] / 2 + d.battery_clearance
    # Dos guías cortas a la derecha dejan una salida central para el cable.
    long_side = rounded_profile(1.8, 2 * half_height - 4, 0.55)
    short_side = rounded_profile(1.8, half_height - 5, 0.55)
    stop = rounded_profile(12, 1.6, 0.55)
    outlines = [long_side.translate((-half_width - 0.9, 0))]
    for side in (-1, 1):
        outlines.append(short_side.translate((half_width + 0.9, side * (half_height + 3) / 2)))
        outlines.append(stop.translate((0, side * (half_height + 0.8))))
    guides = solid(CrossSection.batch_boolean(outlines, OpType.Add), d.floor - 3, d.floor + EPS)
    for side in (-1, 1):
        y = side * separator_screw_y(d)
        guides += tube(0, y, 5.0, d.separator_back, d.floor + EPS)
        guides -= tube(0, y, 1.65, d.separator_back - EPS, d.separator_back + 5.0)
    return guides


def make_separator(d):
    width, height, _ = d.battery_size
    outline = rounded_profile(width + 6, height + 6, 3)
    cover = solid(outline, 0, d.separator_thickness)
    for side in (-1, 1):
        y = side * separator_screw_y(d)
        cover += tube(0, y, 7, 0, d.separator_thickness)
        cover -= tube(0, y, 2.3, -EPS, d.separator_thickness + EPS)
    return cover


def make_base(d):
    outer = rounded_profile(d.width, d.height, d.corner)
    base = solid(outer, d.front_plate, d.depth - 1.2)
    base += tapered(outer, outer.offset(-1.2), d.depth - 1.2 - EPS, d.depth)
    base -= solid(outer.offset(-d.wall), d.front_plate - EPS, d.floor)

    for x, y in screw_centers(d):
        base += tube(x, y, 7.8, d.front_plate, d.floor + EPS)
        base -= tube(x, y, 2.0, d.front_plate - EPS, d.front_plate + 8.6)

    base += pcb_supports(d)
    base += battery_guides(d)
    base -= wall_opening(
        -d.width / 2 - 1, d.esp_xy[1] + d.esp_usb_y_offset,
        d.perf_front - d.esp_usb_above_pcb, 14.5, 8, d.wall,
    )
    base -= wall_opening(
        d.width / 2 - d.wall - 1,
        d.charger_xy[1] + d.charger_usb_y_offset,
        d.perf_front - d.charger_usb_above_pcb, 14.5, 8, d.wall,
    )
    y, z = d.switch_yz
    base -= wall_opening(
        d.width / 2 - d.wall - 1, y, z, *d.switch_slot, d.wall,
    )
    return base


def box(xy, size, start, end):
    return solid(CrossSection.square(size, True).translate(xy), start, end)


def placed_clips(d, clip):
    for x, side in clamp_centers(d):
        y = side * (d.perf_size[1] / 2 + d.clamp_edge_offset)
        yield clip.rotate((180, 0, 0) if side == -1 else (0, 180, 0)).translate((x, y, d.perf_front))


def reference_parts(d):
    tft_mount = d.front_plate + d.tft_standoff
    tft = box(d.tft_xy, d.tft_pcb, tft_mount, tft_mount + d.tft_depth_behind_mount)
    for x, y in tft_centers(d):
        tft -= tube(x, y, 2.5, tft_mount - EPS, tft_mount + d.tft_depth_behind_mount + EPS)
    x, y = d.encoder_xy
    encoder = box((x, y + d.encoder_pcb_dy), d.encoder_pcb, d.front_plate, d.front_plate + d.encoder_depth)
    switch_y, switch_z = d.switch_yz
    switch_depth, switch_width, switch_height = d.switch_body
    switch_x = d.width / 2 - d.wall - switch_depth / 2
    return {
        "tft": tft,
        "vidrio": box(d.display_xy, (40.5, 31.6), d.front_plate + 0.25, tft_mount),
        "encoder": encoder,
        "casquillo": tube(x, y, d.encoder_hole - 0.3, -2.2, d.front_plate),
        "rueda": tube(x, y, 20, -13, -4.5),
        "volver": tube(*d.back_xy, d.back_body[0], d.front_plate, d.front_plate + d.back_body[1]),
        "placa": box((0, 0), d.perf_size[:2], d.perf_front, d.perf_back),
        "reservado bajo placa": box((0, 0), (64, 44), d.perf_back, d.perf_back + 2.5),
        "esp32": box(d.esp_xy, d.esp_size, d.perf_front - d.esp_depth_above_mount, d.perf_front),
        "cargador": box(d.charger_xy, d.charger_size, d.perf_front - d.charger_depth_above_mount, d.perf_front),
        "elevador": box(d.boost_xy, d.boost_size[:2], d.perf_front - d.boost_size[2], d.perf_front),
        "interruptor": box((switch_x, switch_y), (switch_depth, switch_width),
                           switch_z - switch_height / 2, switch_z + switch_height / 2),
        "lipo": box((0, 0), d.battery_size[:2], d.battery_back - d.battery_size[2], d.battery_back),
    }


def check_layout(d, front, base, clip, separator):
    # El primer control usa envolventes conservadoras. Las piezas intencionalmente
    # superpuestas en la visualización no intervienen en esta comprobación.
    parts = {"frontal": front, "base": base, **reference_parts(d)}
    parts["separador"] = separator.translate((0, 0, d.separator_front))
    parts.update({f"presilla {i}": part for i, part in enumerate(placed_clips(d, clip), 1)})
    gap = d.separator_front - (d.perf_back + 2.5 + 1.2)
    if gap < 0.4 or d.clamp_edge_offset < 3.4:
        raise ValueError("Falta holgura para las soldaduras o para insertar la placa universal")
    for (left, a), (right, b) in combinations(parts.items(), 2):
        if (a ^ b).volume() > 0.01:
            raise ValueError(f"Interferencia entre {left} y {right}")


def assembly(d, front, base, clip, separator):
    p = reference_parts(d)
    tft_back = d.front_plate + d.tft_standoff + d.tft_depth_behind_mount
    tft_heads = [tube(x, y, 3.8, tft_back, tft_back + 0.9) for x, y in tft_centers(d)]
    clip_top = d.perf_front - 2.4
    clip_heads = [tube(x, side * (d.perf_size[1] / 2 + d.clamp_edge_offset), 4.6, clip_top - 1, clip_top)
                  for x, side in clamp_centers(d)]
    x, y = d.encoder_xy
    nut = Manifold.cylinder(2, 5.4, -1.0, 6).translate((x, y, -2.4))
    washer = tube(x, y, 11.2, -0.46, -0.02)
    shaft = tube(x, y, 6, -6, -2.2)
    encoder_body = box(d.encoder_xy, (13, 13), d.front_plate, d.front_plate + 7)
    encoder_pcb = box((x, y + d.encoder_pcb_dy), d.encoder_pcb, d.front_plate + 7, d.front_plate + 8.6)
    lut = [
        ("Frontal", "frente", "#b49acf", front),
        ("TFT", "frente", "#336b9b", p["tft"]),
        ("Tornillos TFT", "frente", "#c9c7c9", Manifold.batch_boolean(tft_heads, OpType.Add)),
        ("Vidrio", "frente", "#363b51", p["vidrio"]),
        ("Rueda", "rueda", "#5c4672", p["rueda"]),
        ("Tuerca y arandela", "frente", "#bbb7bb", nut + washer + shaft + p["casquillo"]),
        ("Encoder", "frente", "#4b735d", encoder_pcb + encoder_body),
        ("Volver", "frente", "#d28669", p["volver"] + tube(*d.back_xy, 6.5, -1.6, d.front_plate + EPS)),
        ("Base", "fondo", "#806c9d", base),
        ("LiPo", "celda", "#d4a045", p["lipo"]),
        ("Separador aislante", "separador", "#85b5b0", separator.translate((0, 0, d.separator_front))),
        ("Placa universal", "placa", "#a85d36", p["placa"]),
        ("Presillas", "placa", "#d8c9e6", Manifold.batch_boolean(list(placed_clips(d, clip)), OpType.Add)),
        ("Tornillos de las presillas", "placa", "#8d828d", Manifold.batch_boolean(clip_heads, OpType.Add)),
        ("ESP32", "placa", "#35585a", p["esp32"]),
        ("Cargador", "placa", "#567da8", p["cargador"]),
        ("Elevador", "placa", "#597753", p["elevador"]),
        ("Interruptor", "fondo", "#a59ca5", p["interruptor"]),
    ]
    return lut


def triangle_data(part):
    mesh = part.to_mesh()
    vertices = mesh.vert_properties[mesh.tri_verts, :3]
    normals = np.cross(vertices[:, 1] - vertices[:, 0], vertices[:, 2] - vertices[:, 0])
    lengths = np.linalg.norm(normals, axis=1)
    if np.any(lengths <= 0):
        raise ValueError("La malla contiene triángulos degenerados")
    return vertices, normals / lengths[:, None]


def stl_data(name, part):
    vertices, normals = triangle_data(part)
    data = bytearray(name.ljust(80, b" ") + pack("<I", len(vertices)))
    for triangle, normal in zip(vertices, normals):
        data += pack("<12fH", *normal, *triangle.flatten(), 0)
    return data


def write_stl(path, part):
    if part.status() != Error.NoError or len(part.decompose()) != 1:
        raise ValueError(f"La pieza {path.name} requiere un sólido único válido")
    data = stl_data(path.stem.encode("ascii"), part)
    path.write_bytes(data)
    print(f"{path.name}: {(len(data) - 84) // 50} triángulos, {part.volume():.0f} mm³")


def write_viewer(path, d, scene):
    meshes = [{"label": label, "group": group, "color": color,
               "stl": b64encode(stl_data(b"pupi", part)).decode("ascii")}
              for label, group, color, part in scene]
    payload = dumps({"depth": d.depth, "meshes": meshes}, ensure_ascii=False, separators=(",", ":"))
    html, found = subn(r'(<script id="pupi-meshes" type="application/json">).*?(</script>)',
                      lambda m: m[1] + payload + m[2], path.read_text(), count=1, flags=DOTALL)
    if found != 1:
        raise ValueError("Falta el bloque de mallas de la vista 3D")
    path.write_text(html)


if __name__ == "__main__":
    folder = Path(__file__).resolve().parent
    front, base = make_front(D), make_base(D)
    clip, separator = make_pcb_clip(), make_separator(D)
    check_layout(D, front, base, clip, separator)
    write_stl(folder / "frontal.stl", front)
    write_stl(folder / "base.stl", base.rotate((0, 180, 0)).translate((0, 0, D.depth)))
    write_stl(folder / "presilla-pcb.stl", clip)
    write_stl(folder / "separador-lipo.stl", separator)
    write_viewer(folder / "vista-3d-pupi.html", D, assembly(D, front, base, clip, separator))
