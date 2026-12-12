struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    r0_ = ((_e3.xyzx * vec4<f32>(1f, 0f, 0f, 0f).xxxy) + vec4<f32>(1f, 0f, 0f, 0f).yyyx);
    let _e22 = c[6];
    let _e24 = r0_;
    r1_.y = vec4(dot(_e22, _e24)).y;
    let _e31 = r1_;
    let _e35 = c[2];
    r2_ = (_e31.yyyy * _e35);
    let _e40 = c[5];
    let _e42 = r0_;
    r1_.x = vec4(dot(_e40, _e42)).x;
    let _e50 = c[7];
    let _e52 = r0_;
    r1_.z = vec4(dot(_e50, _e52)).z;
    let _e59 = r1_;
    let _e63 = c[1];
    let _e65 = r2_;
    r0_ = ((_e59.xxxx * _e63) + _e65);
    let _e70 = r1_;
    o2_.x = _e70.x;
    o2_.y = _e70.y;
    o2_.z = _e70.z;
    let _e79 = r1_;
    let _e83 = c[3];
    let _e85 = r0_;
    r0_ = ((_e79.zzzz * _e83) + _e85);
    let _e90 = r0_;
    let _e93 = c[4];
    r0_ = (_e90 + _e93);
    let _e98 = c[8];
    let _e101 = r0_;
    let _e105 = r0_;
    o0_.x = ((_e98.xxxx * -(_e101.wwww)) + _e105.xxxx).x;
    let _e114 = c[8];
    let _e117 = r0_;
    let _e120 = r0_;
    o0_.y = ((_e114.yyyy * _e117.wwww) + _e120.yyyy).y;
    let _e128 = r0_;
    o0_.z = _e128.z;
    o0_.w = _e128.w;
    let _e135 = r0_;
    let _e136 = _e135.zwzw;
    o1_.x = _e136.x;
    o1_.y = _e136.y;
    o2_.w = vec4<f32>(1f, 0f, 0f, 0f).yyyy.w;
    let _e152 = o0_;
    let _e154 = o1_;
    let _e156 = o2_;
    return Output(_e152, _e154, _e156);
}
