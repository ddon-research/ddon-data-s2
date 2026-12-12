struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o3_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v0_;
    r0_ = ((_e5.xyzx * vec4<f32>(1f, 0f, 0f, 0f).xxxy) + vec4<f32>(1f, 0f, 0f, 0f).yyyx);
    let _e24 = c[5];
    let _e26 = r0_;
    r1_.x = vec4(dot(_e24, _e26)).x;
    let _e34 = c[6];
    let _e36 = r0_;
    r1_.y = vec4(dot(_e34, _e36)).y;
    let _e44 = c[7];
    let _e46 = r0_;
    r1_.z = vec4(dot(_e44, _e46)).z;
    let _e54 = c[9];
    r0_.y = _e54.y;
    r0_.z = _e54.z;
    r0_.w = _e54.w;
    let _e63 = r0_;
    let _e67 = c[10];
    let _e70 = r1_;
    let _e72 = ((_e63.yzww * _e67.xxxx) + _e70);
    r0_.x = _e72.x;
    r0_.y = _e72.y;
    r0_.z = _e72.z;
    let _e81 = r0_;
    let _e85 = c[2];
    r1_ = (_e81.yyyy * _e85);
    let _e89 = r0_;
    let _e93 = c[1];
    let _e95 = r1_;
    r1_ = ((_e89.xxxx * _e93) + _e95);
    let _e100 = r0_;
    let _e104 = c[3];
    let _e106 = r1_;
    r0_ = ((_e100.zzzz * _e104) + _e106);
    let _e111 = r0_;
    let _e114 = c[4];
    r0_ = (_e111 + _e114);
    let _e119 = c[8];
    let _e122 = r0_;
    let _e126 = r0_;
    o0_.x = ((_e119.xxxx * -(_e122.wwww)) + _e126.xxxx).x;
    let _e135 = c[8];
    let _e138 = r0_;
    let _e141 = r0_;
    o0_.y = ((_e135.yyyy * _e138.wwww) + _e141.yyyy).y;
    let _e149 = r0_;
    o0_.z = _e149.z;
    o0_.w = _e149.w;
    let _e156 = r0_;
    let _e157 = _e156.zwzw;
    o1_.x = _e157.x;
    o1_.y = _e157.y;
    o2_ = vec4<f32>(1f, 0f, 0f, 0f).yyyx;
    let _e171 = v1_;
    o3_ = _e171.xyxy;
    let _e175 = o0_;
    let _e177 = o1_;
    let _e179 = o2_;
    let _e181 = o3_;
    return Output(_e175, _e177, _e179, _e181);
}
