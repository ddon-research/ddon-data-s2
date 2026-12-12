struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> vFace: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @builtin(position) position: vec4<f32>, @builtin(front_facing) front: bool) -> Output {
    v0_ = in_v0_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    vFace = select(vec4(-1f), vec4(1f), front);
    let _e24 = vPos;
    let _e25 = (vec4<f32>(0.5f, 1f, 8f, 0.0866434f).xxxx + _e24);
    r0_.x = _e25.x;
    r0_.y = _e25.y;
    let _e32 = r0_;
    let _e35 = c[6];
    let _e36 = (_e32 * _e35);
    r0_.x = _e36.x;
    r0_.y = _e36.y;
    let _e43 = r0_;
    let _e48 = textureSample(t0_, s0_, _e43.xy);
    r0_ = _e48;
    let _e51 = r0_;
    let _e56 = c[4];
    r0_.x = (-(_e51.xxxx) + _e56.xxxx).x;
    let _e63 = r0_;
    let _e67 = c[6];
    r0_.x = (_e63.xxxx + -(_e67.zzzz)).x;
    let _e75 = r0_;
    r0_ = (_e75.xxxx + vec4<f32>(0.5f, 1f, 8f, 0.0866434f).yyyy);
    let _e86 = r0_;
    if ((((_e86.x < 0f) || (_e86.y < 0f)) || (_e86.z < 0f)) || (_e86.w < 0f)) {
        discard;
    }
    let _e100 = vFace;
    let _e102 = v0_;
    let _e105 = v0_;
    let _e109 = select(_e105, -(_e102), (_e100 >= vec4(0f)));
    r0_.x = _e109.x;
    r0_.y = _e109.y;
    r0_.z = _e109.z;
    let _e118 = r0_;
    let _e122 = c[2];
    let _e123 = (_e118.yyyy * _e122);
    r1_.x = _e123.x;
    r1_.y = _e123.y;
    r1_.z = _e123.z;
    let _e132 = r0_;
    let _e136 = c[1];
    let _e139 = r1_;
    let _e142 = ((_e132.xxxx * _e136.xyzz) + _e139.xyzz);
    r0_.x = _e142.x;
    r0_.y = _e142.y;
    r0_.w = _e142.w;
    let _e151 = r0_;
    let _e155 = c[3];
    let _e157 = r0_;
    let _e160 = ((_e151.zzzz * _e155) + _e157.xyww);
    r0_.x = _e160.x;
    r0_.y = _e160.y;
    r0_.z = _e160.z;
    let _e169 = r0_;
    r0_.z = ((_e169.zzzz * vec4<f32>(0.5f, 1f, 8f, 0.0866434f).zzzz) + vec4<f32>(0.5f, 1f, 8f, 0.0866434f).zzzz).z;
    let _e189 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e189.zzzz.w))).z;
    let _e199 = r0_;
    let _e201 = r0_;
    let _e210 = ((_e199 * _e201.zzzz) + vec4<f32>(0.5f, 1f, 8f, 0.0866434f).xxxx);
    oC0_.x = _e210.x;
    oC0_.y = _e210.y;
    let _e218 = c[5];
    r0_.x = vec4(log2(abs(_e218.wwww.w))).x;
    let _e228 = r0_;
    oC0_.z = saturate((_e228.xxxx * vec4<f32>(0.5f, 1f, 8f, 0.0866434f).wwww)).z;
    let _e243 = c[7];
    oC0_.w = _e243.xxxx.w;
    let _e249 = oC0_;
    return Output(_e249);
}
