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
var<private> o2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e3 = v0_;
    r0_ = ((_e3.xyzx * vec4<f32>(1f, 0f, 0f, 0f).xxxy) + vec4<f32>(1f, 0f, 0f, 0f).yyyx);
    let _e22 = c[5];
    let _e24 = r0_;
    r1_.x = vec4(dot(_e22, _e24)).x;
    let _e32 = c[6];
    let _e34 = r0_;
    r1_.y = vec4(dot(_e32, _e34)).y;
    let _e42 = c[7];
    let _e44 = r0_;
    r1_.z = vec4(dot(_e42, _e44)).z;
    let _e52 = c[9];
    r0_.y = _e52.y;
    r0_.z = _e52.z;
    r0_.w = _e52.w;
    let _e61 = r0_;
    let _e65 = c[10];
    let _e68 = r1_;
    let _e70 = ((_e61.yzww * _e65.xxxx) + _e68);
    r0_.x = _e70.x;
    r0_.y = _e70.y;
    r0_.z = _e70.z;
    let _e79 = r0_;
    let _e83 = c[2];
    r1_ = (_e79.yyyy * _e83);
    let _e87 = r0_;
    let _e91 = c[1];
    let _e93 = r1_;
    r1_ = ((_e87.xxxx * _e91) + _e93);
    let _e98 = r0_;
    let _e102 = c[3];
    let _e104 = r1_;
    r1_ = ((_e98.zzzz * _e102) + _e104);
    let _e109 = r0_;
    o2_.x = _e109.x;
    o2_.y = _e109.y;
    o2_.z = _e109.z;
    let _e118 = r1_;
    let _e121 = c[4];
    r0_ = (_e118 + _e121);
    let _e126 = c[8];
    let _e129 = r0_;
    let _e133 = r0_;
    o0_.x = ((_e126.xxxx * -(_e129.wwww)) + _e133.xxxx).x;
    let _e142 = c[8];
    let _e145 = r0_;
    let _e148 = r0_;
    o0_.y = ((_e142.yyyy * _e145.wwww) + _e148.yyyy).y;
    let _e156 = r0_;
    o0_.z = _e156.z;
    o0_.w = _e156.w;
    let _e163 = r0_;
    let _e164 = _e163.zwzw;
    o1_.x = _e164.x;
    o1_.y = _e164.y;
    o2_.w = vec4<f32>(1f, 0f, 0f, 0f).yyyy.w;
    let _e180 = o0_;
    let _e182 = o1_;
    let _e184 = o2_;
    return Output(_e180, _e182, _e184);
}
