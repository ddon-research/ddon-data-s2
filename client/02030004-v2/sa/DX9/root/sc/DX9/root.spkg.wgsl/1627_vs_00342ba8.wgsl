struct Output {
    @builtin(position) out_6_0_: vec4<f32>,
    @location(2) out_6_1_: vec4<f32>,
    @location(3) out_6_2_: vec4<f32>,
    @location(4) out_6_3_: vec4<f32>,
    @location(5) out_6_4_: vec4<f32>,
    @location(6) out_6_5_: vec4<f32>,
    @location(7) out_6_6_: vec4<f32>,
    @location(8) out_6_7_: vec4<f32>,
    @location(9) out_6_8_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> o2_: vec4<f32>;
var<private> o3_: vec4<f32>;
var<private> o4_: vec4<f32>;
var<private> o5_: vec4<f32>;
var<private> o6_: vec4<f32>;
var<private> o7_: vec4<f32>;
var<private> o8_: vec4<f32>;
var<private> o0_: vec4<f32>;
var<private> o1_: vec4<f32>;

@vertex 
fn main(@location(0) in_v0_: vec4<f32>) -> Output {
    v0_ = in_v0_;
    let _e4 = c[1];
    let _e7 = v0_;
    let _e9 = (-(_e4) + _e7.zwzw);
    o2_.x = _e9.x;
    o2_.y = _e9.y;
    let _e17 = c[1];
    let _e20 = v0_;
    let _e21 = (_e17.xyxy + _e20);
    o2_.z = _e21.z;
    o2_.w = _e21.w;
    let _e29 = c[2];
    let _e32 = v0_;
    let _e34 = (-(_e29) + _e32.zwzw);
    o3_.x = _e34.x;
    o3_.y = _e34.y;
    let _e42 = c[2];
    let _e45 = v0_;
    let _e46 = (_e42.xyxy + _e45);
    o3_.z = _e46.z;
    o3_.w = _e46.w;
    let _e54 = c[3];
    let _e57 = v0_;
    let _e59 = (-(_e54) + _e57.zwzw);
    o4_.x = _e59.x;
    o4_.y = _e59.y;
    let _e67 = c[3];
    let _e70 = v0_;
    let _e71 = (_e67.xyxy + _e70);
    o4_.z = _e71.z;
    o4_.w = _e71.w;
    let _e79 = c[4];
    let _e82 = v0_;
    let _e84 = (-(_e79) + _e82.zwzw);
    o5_.x = _e84.x;
    o5_.y = _e84.y;
    let _e92 = c[4];
    let _e95 = v0_;
    let _e96 = (_e92.xyxy + _e95);
    o5_.z = _e96.z;
    o5_.w = _e96.w;
    let _e104 = c[5];
    let _e107 = v0_;
    let _e109 = (-(_e104) + _e107.zwzw);
    o6_.x = _e109.x;
    o6_.y = _e109.y;
    let _e117 = c[5];
    let _e120 = v0_;
    let _e121 = (_e117.xyxy + _e120);
    o6_.z = _e121.z;
    o6_.w = _e121.w;
    let _e129 = c[6];
    let _e132 = v0_;
    let _e134 = (-(_e129) + _e132.zwzw);
    o7_.x = _e134.x;
    o7_.y = _e134.y;
    let _e142 = c[6];
    let _e145 = v0_;
    let _e146 = (_e142.xyxy + _e145);
    o7_.z = _e146.z;
    o7_.w = _e146.w;
    let _e154 = c[7];
    let _e157 = v0_;
    let _e159 = (-(_e154) + _e157.zwzw);
    o8_.x = _e159.x;
    o8_.y = _e159.y;
    let _e167 = c[7];
    let _e170 = v0_;
    let _e171 = (_e167.xyxy + _e170);
    o8_.z = _e171.z;
    o8_.w = _e171.w;
    let _e179 = c[8];
    let _e183 = v0_;
    o0_.x = (-(_e179.xxxx) + _e183.xxxx).x;
    let _e191 = c[8];
    let _e194 = v0_;
    o0_.y = (_e191.yyyy + _e194.yyyy).y;
    let _e205 = vec4<f32>(0f, 1f, 0f, 0f).xyxy;
    o0_.z = _e205.z;
    o0_.w = _e205.w;
    let _e218 = v0_;
    o1_ = (vec4<f32>(0f, 1f, 0f, 0f).yyxx * _e218.zwzz);
    let _e223 = o0_;
    let _e225 = o1_;
    let _e227 = o2_;
    let _e229 = o3_;
    let _e231 = o4_;
    let _e233 = o5_;
    let _e235 = o6_;
    let _e237 = o7_;
    let _e239 = o8_;
    return Output(_e223, _e225, _e227, _e229, _e231, _e233, _e235, _e237, _e239);
}
