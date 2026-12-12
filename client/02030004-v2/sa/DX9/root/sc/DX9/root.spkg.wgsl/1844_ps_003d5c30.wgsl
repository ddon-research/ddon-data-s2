struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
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
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @builtin(position) position: vec4<f32>, @builtin(front_facing) front: bool) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    vFace = select(vec4(-1f), vec4(1f), front);
    let _e26 = vPos;
    let _e27 = (vec4<f32>(0.5f, 1f, 8f, 0.0866434f).xxxx + _e26);
    r0_.x = _e27.x;
    r0_.y = _e27.y;
    let _e34 = r0_;
    let _e37 = c[6];
    let _e38 = (_e34 * _e37);
    r0_.x = _e38.x;
    r0_.y = _e38.y;
    let _e45 = r0_;
    let _e50 = textureSample(t0_, s0_, _e45.xy);
    r0_ = _e50;
    let _e54 = c[4];
    let _e57 = v0_;
    let _e60 = r0_;
    r0_.x = ((_e54.xxxx * _e57.wwww) + -(_e60.xxxx)).x;
    let _e69 = r0_;
    let _e73 = c[6];
    r0_.x = (_e69.xxxx + -(_e73.zzzz)).x;
    let _e81 = r0_;
    r0_ = (_e81.xxxx + vec4<f32>(0.5f, 1f, 8f, 0.0866434f).yyyy);
    let _e92 = r0_;
    if ((((_e92.x < 0f) || (_e92.y < 0f)) || (_e92.z < 0f)) || (_e92.w < 0f)) {
        discard;
    }
    let _e106 = vFace;
    let _e108 = v1_;
    let _e111 = v1_;
    let _e115 = select(_e111, -(_e108), (_e106 >= vec4(0f)));
    r0_.x = _e115.x;
    r0_.y = _e115.y;
    r0_.z = _e115.z;
    let _e124 = r0_;
    let _e128 = c[2];
    let _e129 = (_e124.yyyy * _e128);
    r1_.x = _e129.x;
    r1_.y = _e129.y;
    r1_.z = _e129.z;
    let _e138 = r0_;
    let _e142 = c[1];
    let _e145 = r1_;
    let _e148 = ((_e138.xxxx * _e142.xyzz) + _e145.xyzz);
    r0_.x = _e148.x;
    r0_.y = _e148.y;
    r0_.w = _e148.w;
    let _e157 = r0_;
    let _e161 = c[3];
    let _e163 = r0_;
    let _e166 = ((_e157.zzzz * _e161) + _e163.xyww);
    r0_.x = _e166.x;
    r0_.y = _e166.y;
    r0_.z = _e166.z;
    let _e175 = r0_;
    r0_.z = ((_e175.zzzz * vec4<f32>(0.5f, 1f, 8f, 0.0866434f).zzzz) + vec4<f32>(0.5f, 1f, 8f, 0.0866434f).zzzz).z;
    let _e195 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e195.zzzz.w))).z;
    let _e205 = r0_;
    let _e207 = r0_;
    let _e216 = ((_e205 * _e207.zzzz) + vec4<f32>(0.5f, 1f, 8f, 0.0866434f).xxxx);
    oC0_.x = _e216.x;
    oC0_.y = _e216.y;
    let _e224 = c[5];
    r0_.x = vec4(log2(abs(_e224.wwww.w))).x;
    let _e234 = r0_;
    oC0_.z = saturate((_e234.xxxx * vec4<f32>(0.5f, 1f, 8f, 0.0866434f).wwww)).z;
    let _e249 = c[7];
    oC0_.w = _e249.xxxx.w;
    let _e255 = oC0_;
    return Output(_e255);
}
