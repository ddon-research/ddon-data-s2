struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> vPos: vec4<f32>;
var<private> vFace: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @builtin(position) position: vec4<f32>, @builtin(front_facing) front: bool) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    vFace = select(vec4(-1f), vec4(1f), front);
    let _e28 = vPos;
    let _e29 = (vec4<f32>(0.5f, 1f, 8f, 0.0866434f).xxxx + _e28);
    r0_.x = _e29.x;
    r0_.y = _e29.y;
    let _e36 = r0_;
    let _e39 = c[7];
    let _e40 = (_e36 * _e39);
    r0_.x = _e40.x;
    r0_.y = _e40.y;
    let _e47 = r0_;
    let _e52 = textureSample(t1_, s1_, _e47.xy);
    r0_ = _e52;
    let _e55 = v2_;
    let _e60 = textureSample(t0_, s0_, _e55.xy);
    r1_ = _e60;
    let _e63 = r1_;
    let _e67 = c[5];
    r0_.y = (_e63.wwww * _e67.wwww).y;
    let _e74 = r0_;
    let _e78 = c[4];
    r0_.y = (_e74.yyyy * _e78.xxxx).y;
    let _e85 = r0_;
    let _e88 = v0_;
    let _e91 = r0_;
    r0_.x = ((_e85.yyyy * _e88.wwww) + -(_e91.xxxx)).x;
    let _e100 = r0_;
    let _e103 = v0_;
    let _e107 = c[7];
    oC0_.w = saturate(((_e100.yyyy * _e103.wwww) + _e107.zzzz)).w;
    let _e116 = r0_;
    let _e120 = c[7];
    r0_.x = (_e116.xxxx + -(_e120.zzzz)).x;
    let _e128 = r0_;
    r0_ = (_e128.xxxx + vec4<f32>(0.5f, 1f, 8f, 0.0866434f).yyyy);
    let _e139 = r0_;
    if ((((_e139.x < 0f) || (_e139.y < 0f)) || (_e139.z < 0f)) || (_e139.w < 0f)) {
        discard;
    }
    let _e153 = vFace;
    let _e155 = v1_;
    let _e158 = v1_;
    let _e162 = select(_e158, -(_e155), (_e153 >= vec4(0f)));
    r0_.x = _e162.x;
    r0_.y = _e162.y;
    r0_.z = _e162.z;
    let _e171 = r0_;
    let _e175 = c[2];
    let _e176 = (_e171.yyyy * _e175);
    r1_.x = _e176.x;
    r1_.y = _e176.y;
    r1_.z = _e176.z;
    let _e185 = r0_;
    let _e189 = c[1];
    let _e192 = r1_;
    let _e195 = ((_e185.xxxx * _e189.xyzz) + _e192.xyzz);
    r0_.x = _e195.x;
    r0_.y = _e195.y;
    r0_.w = _e195.w;
    let _e204 = r0_;
    let _e208 = c[3];
    let _e210 = r0_;
    let _e213 = ((_e204.zzzz * _e208) + _e210.xyww);
    r0_.x = _e213.x;
    r0_.y = _e213.y;
    r0_.z = _e213.z;
    let _e222 = r0_;
    r0_.z = ((_e222.zzzz * vec4<f32>(0.5f, 1f, 8f, 0.0866434f).zzzz) + vec4<f32>(0.5f, 1f, 8f, 0.0866434f).zzzz).z;
    let _e242 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e242.zzzz.w))).z;
    let _e252 = r0_;
    let _e254 = r0_;
    let _e263 = ((_e252 * _e254.zzzz) + vec4<f32>(0.5f, 1f, 8f, 0.0866434f).xxxx);
    oC0_.x = _e263.x;
    oC0_.y = _e263.y;
    let _e271 = c[6];
    r0_.x = vec4(log2(abs(_e271.wwww.w))).x;
    let _e281 = r0_;
    oC0_.z = saturate((_e281.xxxx * vec4<f32>(0.5f, 1f, 8f, 0.0866434f).wwww)).z;
    let _e295 = oC0_;
    return Output(_e295);
}
