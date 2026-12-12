struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
    @location(4) out_6_3_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r0_: vec4<f32>;
var<private> o1_: vec4<f32>;
var<private> r1_: vec4<f32>;
var<private> o2_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o3_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e4 = c[2];
    let _e7 = v0_;
    let _e11 = c[2];
    let _e12 = mix(_e11, _e7.zwzw, _e4.zzzz);
    r0_.x = _e12.x;
    r0_.y = _e12.y;
    let _e19 = r0_;
    let _e22 = c[3];
    let _e23 = max(_e19, _e22);
    r0_.x = _e23.x;
    r0_.y = _e23.y;
    let _e30 = r0_;
    let _e33 = c[3];
    let _e35 = min(_e30, _e33.zwzw);
    o1_.x = _e35.x;
    o1_.y = _e35.y;
    let _e43 = c[2];
    r0_.z = _e43.z;
    r0_.w = _e43.w;
    let _e50 = r0_;
    let _e59 = r0_;
    r0_.x = ((_e50.wwww * vec4<f32>(0.5f, 0f, 1f, 0f).xxxx) + _e59.zzzz).x;
    let _e67 = r0_;
    let _e70 = v0_;
    let _e74 = c[2];
    let _e75 = mix(_e74, _e70.zwzw, _e67.xxxx);
    r1_.x = _e75.x;
    r1_.y = _e75.y;
    let _e82 = r1_;
    let _e85 = c[3];
    let _e86 = max(_e82, _e85);
    r0_.x = _e86.x;
    r0_.y = _e86.y;
    let _e93 = r0_;
    let _e97 = c[3];
    let _e98 = min(_e93.xyxy, _e97);
    o1_.z = _e98.z;
    o1_.w = _e98.w;
    let _e106 = c[2];
    let _e110 = c[2];
    r0_.x = (_e106.wwww + _e110.zzzz).x;
    let _e117 = r0_;
    let _e120 = v0_;
    let _e124 = c[2];
    let _e125 = mix(_e124, _e120.zwzw, _e117.xxxx);
    r1_.x = _e125.x;
    r1_.y = _e125.y;
    let _e132 = r1_;
    let _e135 = c[3];
    let _e136 = max(_e132, _e135);
    r0_.x = _e136.x;
    r0_.y = _e136.y;
    let _e143 = r0_;
    let _e146 = c[3];
    let _e148 = min(_e143, _e146.zwzw);
    o2_.x = _e148.x;
    o2_.y = _e148.y;
    let _e156 = c[1];
    let _e160 = v0_;
    o0_.x = (-(_e156.xxxx) + _e160.xxxx).x;
    let _e168 = c[1];
    let _e171 = v0_;
    o0_.y = (_e168.yyyy + _e171.yyyy).y;
    let _e182 = vec4<f32>(0.5f, 0f, 1f, 0f).xyyz;
    o0_.z = _e182.z;
    o0_.w = _e182.w;
    let _e193 = vec4<f32>(0.5f, 0f, 1f, 0f).yyyy;
    o2_.z = _e193.z;
    o2_.w = _e193.w;
    o3_ = vec4<f32>(0.5f, 0f, 1f, 0f).zyyy;
    let _e207 = o0_;
    let _e209 = o1_;
    let _e211 = o2_;
    let _e213 = o3_;
    return Output(_e207, _e209, _e211, _e213);
}
