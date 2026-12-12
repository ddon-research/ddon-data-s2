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
    r1_ = ((_e100.zzzz * _e104) + _e106);
    let _e111 = r0_;
    o3_.x = _e111.x;
    o3_.y = _e111.y;
    o3_.z = _e111.z;
    let _e120 = r1_;
    let _e123 = c[4];
    r0_ = (_e120 + _e123);
    let _e128 = c[8];
    let _e131 = r0_;
    let _e135 = r0_;
    o0_.x = ((_e128.xxxx * -(_e131.wwww)) + _e135.xxxx).x;
    let _e144 = c[8];
    let _e147 = r0_;
    let _e150 = r0_;
    o0_.y = ((_e144.yyyy * _e147.wwww) + _e150.yyyy).y;
    let _e158 = r0_;
    o0_.z = _e158.z;
    o0_.w = _e158.w;
    let _e165 = r0_;
    let _e166 = _e165.zwzw;
    o1_.x = _e166.x;
    o1_.y = _e166.y;
    o2_ = vec4<f32>(1f, 0f, 0f, 0f).yyyx;
    o3_.w = vec4<f32>(1f, 0f, 0f, 0f).yyyy.w;
    let _e189 = v1_;
    o4_ = _e189.xyxy;
    let _e193 = o0_;
    let _e195 = o1_;
    let _e197 = o2_;
    let _e199 = o3_;
    let _e201 = o4_;
    return Output(_e193, _e195, _e197, _e199, _e201);
}
