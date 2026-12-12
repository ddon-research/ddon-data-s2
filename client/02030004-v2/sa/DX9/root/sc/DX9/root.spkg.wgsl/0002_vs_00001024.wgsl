struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(0) out_6_1_: vec4<f32>,
    @location(2) out_6_2_: vec4<f32>,
    @location(3) out_6_3_: vec4<f32>,
    @location(4) out_6_4_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
var<private> r2_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o4_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e5 = v0_;
    r0_ = ((_e5.xyzx * vec4<f32>(1f, 0f, 0f, 0f).xxxy) + vec4<f32>(1f, 0f, 0f, 0f).yyyx);
    let _e24 = c[6];
    let _e26 = r0_;
    r1_.y = vec4(dot(_e24, _e26)).y;
    let _e33 = r1_;
    let _e37 = c[2];
    r2_ = (_e33.yyyy * _e37);
    let _e42 = c[5];
    let _e44 = r0_;
    r1_.x = vec4(dot(_e42, _e44)).x;
    let _e52 = c[7];
    let _e54 = r0_;
    r1_.z = vec4(dot(_e52, _e54)).z;
    let _e61 = r1_;
    let _e65 = c[1];
    let _e67 = r2_;
    r0_ = ((_e61.xxxx * _e65) + _e67);
    let _e72 = r1_;
    o3_.x = _e72.x;
    o3_.y = _e72.y;
    o3_.z = _e72.z;
    let _e81 = r1_;
    let _e85 = c[3];
    let _e87 = r0_;
    r0_ = ((_e81.zzzz * _e85) + _e87);
    let _e92 = r0_;
    let _e95 = c[4];
    r0_ = (_e92 + _e95);
    let _e100 = c[8];
    let _e103 = r0_;
    let _e107 = r0_;
    o0_.x = ((_e100.xxxx * -(_e103.wwww)) + _e107.xxxx).x;
    let _e116 = c[8];
    let _e119 = r0_;
    let _e122 = r0_;
    o0_.y = ((_e116.yyyy * _e119.wwww) + _e122.yyyy).y;
    let _e130 = r0_;
    o0_.z = _e130.z;
    o0_.w = _e130.w;
    let _e137 = r0_;
    let _e138 = _e137.zwzw;
    o1_.x = _e138.x;
    o1_.y = _e138.y;
    o2_ = vec4<f32>(1f, 0f, 0f, 0f).yyyx;
    o3_.w = vec4<f32>(1f, 0f, 0f, 0f).yyyy.w;
    let _e161 = v1_;
    o4_ = _e161.xyxy;
    let _e165 = o0_;
    let _e167 = o1_;
    let _e169 = o2_;
    let _e171 = o3_;
    let _e173 = o4_;
    return Output(_e165, _e167, _e169, _e171, _e173);
}
