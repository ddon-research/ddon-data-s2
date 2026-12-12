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
    let _e66 = v0_;
    r0_.y = (_e63.wwww * _e66.wwww).y;
    let _e73 = r0_;
    let _e77 = c[5];
    r0_.y = (_e73.yyyy * _e77.wwww).y;
    let _e84 = r0_;
    let _e88 = c[4];
    let _e91 = r0_;
    r0_.x = ((_e84.yyyy * _e88.xxxx) + -(_e91.xxxx)).x;
    let _e101 = c[7];
    r0_.z = _e101.zzzz.z;
    let _e107 = r0_;
    let _e111 = c[4];
    let _e114 = r0_;
    oC0_.w = saturate(((_e107.yyyy * _e111.xxxx) + _e114.zzzz)).w;
    let _e123 = r0_;
    let _e127 = c[7];
    r0_.x = (_e123.xxxx + -(_e127.zzzz)).x;
    let _e135 = r0_;
    r0_ = (_e135.xxxx + vec4<f32>(0.5f, 1f, 8f, 0.0866434f).yyyy);
    let _e146 = r0_;
    if ((((_e146.x < 0f) || (_e146.y < 0f)) || (_e146.z < 0f)) || (_e146.w < 0f)) {
        discard;
    }
    let _e160 = vFace;
    let _e162 = v1_;
    let _e165 = v1_;
    let _e169 = select(_e165, -(_e162), (_e160 >= vec4(0f)));
    r0_.x = _e169.x;
    r0_.y = _e169.y;
    r0_.z = _e169.z;
    let _e178 = r0_;
    let _e182 = c[2];
    let _e183 = (_e178.yyyy * _e182);
    r1_.x = _e183.x;
    r1_.y = _e183.y;
    r1_.z = _e183.z;
    let _e192 = r0_;
    let _e196 = c[1];
    let _e199 = r1_;
    let _e202 = ((_e192.xxxx * _e196.xyzz) + _e199.xyzz);
    r0_.x = _e202.x;
    r0_.y = _e202.y;
    r0_.w = _e202.w;
    let _e211 = r0_;
    let _e215 = c[3];
    let _e217 = r0_;
    let _e220 = ((_e211.zzzz * _e215) + _e217.xyww);
    r0_.x = _e220.x;
    r0_.y = _e220.y;
    r0_.z = _e220.z;
    let _e229 = r0_;
    r0_.z = ((_e229.zzzz * vec4<f32>(0.5f, 1f, 8f, 0.0866434f).zzzz) + vec4<f32>(0.5f, 1f, 8f, 0.0866434f).zzzz).z;
    let _e249 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e249.zzzz.w))).z;
    let _e259 = r0_;
    let _e261 = r0_;
    let _e270 = ((_e259 * _e261.zzzz) + vec4<f32>(0.5f, 1f, 8f, 0.0866434f).xxxx);
    oC0_.x = _e270.x;
    oC0_.y = _e270.y;
    let _e278 = c[6];
    r0_.x = vec4(log2(abs(_e278.wwww.w))).x;
    let _e288 = r0_;
    oC0_.z = saturate((_e288.xxxx * vec4<f32>(0.5f, 1f, 8f, 0.0866434f).wwww)).z;
    let _e302 = oC0_;
    return Output(_e302);
}
