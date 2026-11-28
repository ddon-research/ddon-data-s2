"""Count rendered and stub definitions per client subsystem in a reconstructor bundle (list only).

A method with ELF code is a `// Address: 0x` comment the bundle writes above its definition;
a stub is a `DDON_STUB("...")` line (its body is not reconstructed); the rest have a body. Each .cpp file is assigned to its DWARF source tree through the export's
`export.json` (bundle path -> src path) and to a subsystem by the stem patterns below, which
group by name: the grouping is the docs' own, not a DWARF fact.

Run: python -X utf8 -I subsystem_counts.py <bundle dir> <export.json>
"""
import collections
import json
import os
import re
import sys

bundle, export = sys.argv[1], sys.argv[2]
src_of = {f["bundle"]: f["src"] for f in json.load(open(export, encoding="utf-8"))["files"]}

# First match wins. Patterns match the file stem.
SUBSYSTEMS = [
    ("network", r"^(MtNet|nNetwork|sNetwork|cNet|C2S|S2C|C2L|L2C|cCaplink|sCaplink|cHttp|sHttp|cWebsocket|cSeedServer|sRemoteProcedure|cRemote|nPacket|cPacket|MtCipher|cCamellia|sChat|sContext)"),
    ("resource", r"^(cResource|sResource|rArchive|MtSerializer|MtStream|MtDataReader|MtDataWriter|MtFile|sFile|rTbl2|cArcLoader|sArchiveManager|rArchiveImport|rArchiveListArray|res_ptr|MtXml|MtJson)"),
    ("gui", r"^(sGUI|uGUI|rGUI|cGUI|nGUI|sMenu|cMenu|uMenu|sLayout|rLayout|sDialog|sSystemFont|sInputText|sCommonDialog)"),
    ("render", r"^(sRender|nDraw|sShader|rShader|rTexture|rModel|rMaterial|uModel|uBaseModel|sScene|uScreen|uFilter|uShadow|sShadow|uLight|sLight|rSceneTexture|rRenderTarget|sPrimitive|cPrim|nPrim|uSky|rSky|uWater|uFog|uCloud|rCloud|sGrass|uGrass|rGrass|cInstancing|cLightVolume|uEnvMap|uDPEnvMap|uMirror|uReflection|sOccluder|rOccluder|uOccluder|sEffect|uEffect|cEffect|nEffect|rEffect|cParticle|sGpuParticle|uBaseEffect|uSimpleEffect|uSynchroEffect|uProjection|rVertices|cDraw|uTextureBlend|sEnvMap|sCapture)"),
    ("sound", r"^(sSound|rSound|cSound|nSound|uSound)"),
    ("input", r"^(sPad|sMouse|sKeyboard|sInputManager|sHID|sVibration|rVibration|sKeyboardInterface)"),
    ("camera", r"^(sCamera|uCamera|rCamera|uFreeCamera|uMotionCamera|uOrthoCamera|cCamera)"),
    ("physics-collision", r"^(nPhysics|sPhysics|uPhysics|sCollision|nCollision|rCollision|uScrollCollision|cBVH|cDynamicBVH|cGridCollision|rRigidBody|uRigidBody|rRagdoll|uRagdoll|sObjCollision|sAreaHit|cAreaHit|rDynamicSbc|uDynamicSbc|cColliderParam|uSoftBody|uSimSoftBody|rConvexHull|rGeometry|uGeometry)"),
    ("animation", r"^(nMotion|rMotion|uModelMotion|uJointAnimator|rCns|uCns|cpChain|uChain|cSwing|rSwing|uSwing|rFacial|uFacial|rFullbodyIK|uFullbodyIK|rConstraint|uConstraint|rDeformWeightMap|sBakingJoint)"),
    ("ai", r"^(sAI|cAI|nAI|rAI|uAI|cFSM|nFsm|rFSM|cState|rkThink|cpEm|nEnemy)"),
    ("framework-core", r"^(Mt|cSystem|sMain|sApp|cUnit|sUnit|uCoord|cArea|sArea|aBase|nAutomation|sSyncPoint|nSyncPoint|sCoprocessor|cCoprocessor|sTool|sBenchmark|sPlatformUtil|sSavedata|sUserManager|sDDOMain|sZone|cZone|nZone|rZone)"),
]

def tree_of(rel):
    src = src_of.get(rel, "")
    return src.split("/")[0] if src else "unmapped"

counts = collections.defaultdict(lambda: [0, 0])  # (subsystem, tree) -> [methods with code, stubs]
for root, _, files in os.walk(bundle):
    for name in files:
        if not name.endswith((".cpp", ".h")):
            continue
        path = os.path.join(root, name)
        rel = os.path.relpath(path, bundle).replace(os.sep, "/")
        stem = name.rsplit(".", 1)[0]
        sub = next((s for s, p in SUBSYSTEMS if re.match(p, stem)), "game")
        key = (sub, tree_of(rel))
        text = open(path, encoding="utf-8", errors="replace").read()
        counts[key][0] += len(re.findall(r"// Address: 0x", text))
        counts[key][1] += len(re.findall(r'DDON_STUB\("', text))
tot = collections.defaultdict(lambda: [0, 0])
for (sub, tree), (d, s) in sorted(counts.items()):
    print(f"{sub}\t{tree}\twith code {d}\tstubs {s}\tbodies {d - s}")
    tot[sub][0] += d
    tot[sub][1] += s
print("== by subsystem")
for sub, (d, s) in sorted(tot.items()):
    print(f"{sub}\twith code {d}\tstubs {s}\tbodies {d - s}\tshare {100 * (d - s) / d:.0f}%")
d = sum(v[0] for v in tot.values()); s = sum(v[1] for v in tot.values())
print(f"all\twith code {d}\tstubs {s}\tbodies {d - s}")
