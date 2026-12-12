struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
    @location(4) out_6_3_: vec4<f32>,
    @location(5) out_6_4_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o4_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>, @location(1) in_v1_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    let _e6 = c[2];
    let _e9 = v0_;
    let _e13 = c[2];
    let _e14 = mix(_e13, _e9.zwzw, _e6.zzzz);
    r0_.x = _e14.x;
    r0_.y = _e14.y;
    let _e21 = r0_;
    let _e24 = c[3];
    let _e25 = max(_e21, _e24);
    r0_.x = _e25.x;
    r0_.y = _e25.y;
    let _e32 = r0_;
    let _e35 = c[3];
    let _e37 = min(_e32, _e35.zwzw);
    o1_.x = _e37.x;
    o1_.y = _e37.y;
    let _e45 = c[2];
    r0_.z = _e45.z;
    r0_.w = _e45.w;
    let _e52 = r0_;
    let _e61 = r0_;
    r0_ = ((_e52.wwww * vec4<f32>(0.33333334f, 0.6666667f, 0f, 1f).xxyy) + _e61.zzzz);
    let _e67 = r0_;
    let _e69 = v0_;
    let _e73 = c[2];
    r1_ = mix(_e73.xyxy, _e69.zwzw, _e67);
    let _e78 = r1_;
    let _e81 = c[3];
    r0_ = max(_e78, _e81.xyxy);
    let _e86 = r0_;
    let _e90 = c[3];
    let _e91 = min(_e86.xyxy, _e90);
    o1_.z = _e91.z;
    o1_.w = _e91.w;
    let _e99 = c[2];
    let _e103 = c[2];
    r0_.x = (_e99.wwww + _e103.zzzz).x;
    let _e110 = r0_;
    let _e113 = v0_;
    let _e117 = c[2];
    let _e118 = mix(_e117, _e113.zwzw, _e110.xxxx);
    r1_.x = _e118.x;
    r1_.y = _e118.y;
    let _e125 = r1_;
    let _e128 = c[3];
    let _e129 = max(_e125, _e128);
    r0_.x = _e129.x;
    r0_.y = _e129.y;
    let _e136 = r0_;
    let _e140 = c[3];
    o2_ = min(_e136.zwxy, _e140.zwzw);
    let _e146 = c[1];
    let _e150 = v0_;
    o0_.x = (-(_e146.xxxx) + _e150.xxxx).x;
    let _e158 = c[1];
    let _e161 = v0_;
    o0_.y = (_e158.yyyy + _e161.yyyy).y;
    let _e171 = vec4<f32>(0.33333334f, 0.6666667f, 0f, 1f);
    o0_.z = _e171.z;
    o0_.w = _e171.w;
    let _e184 = v1_;
    o3_ = (vec4<f32>(0.33333334f, 0.6666667f, 0f, 1f).wwzz * _e184.xyxx);
    o4_ = vec4<f32>(0.33333334f, 0.6666667f, 0f, 1f).wzzz;
    let _e196 = o0_;
    let _e198 = o1_;
    let _e200 = o2_;
    let _e202 = o3_;
    let _e204 = o4_;
    return Output(_e196, _e198, _e200, _e202, _e204);
}
