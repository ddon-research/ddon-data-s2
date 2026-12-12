struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> vFace: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(2) in_v0_: vec4<f32>, @location(3) in_v1_: vec4<f32>, @location(4) in_v2_: vec4<f32>, @builtin(front_facing) front: bool) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    vFace = select(vec4(-1f), vec4(1f), front);
    let _e14 = v2_;
    let _e19 = textureSample(t0_, s0_, _e14.xy);
    r0_ = _e19;
    let _e22 = r0_;
    let _e25 = v0_;
    r0_.x = (_e22.wwww * _e25.wwww).x;
    let _e33 = c[5];
    r0_.w = _e33.wwww.w;
    let _e39 = r0_;
    let _e42 = r0_;
    let _e47 = c[4];
    r0_.x = ((_e39.xxxx * -(_e42.wwww)) + _e47.xxxx).x;
    let _e55 = r0_;
    r0_ = select(vec4<f32>(-1f, -0f, 8f, 0.5f).yyyy, vec4<f32>(-1f, -0f, 8f, 0.5f).xxxx, (_e55.xxxx >= vec4(0f)));
    let _e75 = r0_;
    if ((((_e75.x < 0f) || (_e75.y < 0f)) || (_e75.z < 0f)) || (_e75.w < 0f)) {
        discard;
    }
    let _e89 = vFace;
    let _e91 = v1_;
    let _e94 = v1_;
    let _e98 = select(_e94, -(_e91), (_e89 >= vec4(0f)));
    r0_.x = _e98.x;
    r0_.y = _e98.y;
    r0_.z = _e98.z;
    let _e107 = r0_;
    let _e111 = c[2];
    let _e112 = (_e107.yyyy * _e111);
    r1_.x = _e112.x;
    r1_.y = _e112.y;
    r1_.z = _e112.z;
    let _e121 = r0_;
    let _e125 = c[1];
    let _e128 = r1_;
    let _e131 = ((_e121.xxxx * _e125.xyzz) + _e128.xyzz);
    r0_.x = _e131.x;
    r0_.y = _e131.y;
    r0_.w = _e131.w;
    let _e140 = r0_;
    let _e144 = c[3];
    let _e146 = r0_;
    let _e149 = ((_e140.zzzz * _e144) + _e146.xyww);
    r0_.x = _e149.x;
    r0_.y = _e149.y;
    r0_.z = _e149.z;
    let _e158 = r0_;
    r0_.z = ((_e158.zzzz * vec4<f32>(-1f, -0f, 8f, 0.5f).zzzz) + vec4<f32>(-1f, -0f, 8f, 0.5f).zzzz).z;
    let _e178 = r0_;
    r0_.z = vec4(inverseSqrt(abs(_e178.zzzz.w))).z;
    let _e188 = r0_;
    let _e190 = r0_;
    let _e199 = ((_e188 * _e190.zzzz) + vec4<f32>(-1f, -0f, 8f, 0.5f).wwww);
    oC0_.x = _e199.x;
    oC0_.y = _e199.y;
    let _e207 = c[6];
    r0_.x = vec4(log2(abs(_e207.wwww.w))).x;
    let _e217 = r0_;
    oC0_.z = saturate((_e217.xxxx * vec4<f32>(0.0866434f, 0f, 0f, 0f).xxxx)).z;
    let _e232 = c[7];
    oC0_.w = _e232.xxxx.w;
    let _e238 = oC0_;
    return Output(_e238);
}
