struct Output {
    @location(0) out_8_0_: vec4<f32>,
}

var<private> v0_: vec4<f32>;
var<private> v1_: vec4<f32>;
var<private> v2_: vec4<f32>;
var<private> vPos: vec4<f32>;
@group(1) @binding(0) 
var t0_: texture_2d<f32>;
@group(1) @binding(1) 
var s0_: sampler;
var<private> r0_: vec4<f32>;
@group(0) @binding(0) 
var<uniform> c: array<vec4<f32>, 256>;
var<private> r1_: vec4<f32>;
@group(1) @binding(2) 
var t1_: texture_2d<f32>;
@group(1) @binding(3) 
var s1_: sampler;
var<private> oC0_: vec4<f32>;

@fragment 
fn main(@location(0) in_v0_: vec4<f32>, @location(2) in_v1_: vec4<f32>, @location(3) in_v2_: vec4<f32>, @builtin(position) position: vec4<f32>) -> Output {
    v0_ = in_v0_;
    v1_ = in_v1_;
    v2_ = in_v2_;
    vPos = (position - vec4<f32>(0.5f, 0.5f, 0f, 0f));
    let _e15 = v2_;
    let _e16 = _e15.zwzw;
    let _e21 = textureSample(t0_, s0_, _e16.xy);
    r0_ = _e21;
    let _e24 = r0_;
    let _e27 = v1_;
    r0_.x = (_e24.wwww * _e27.wwww).x;
    let _e34 = r0_;
    let _e37 = v1_;
    let _e41 = c[1];
    r0_.y = ((_e34.wwww * _e37.wwww) + -(_e41.xxxx)).y;
    let _e50 = r0_;
    r1_ = select(vec4<f32>(-0f, -1f, 0.5f, 1f).yyyy, vec4<f32>(-0f, -1f, 0.5f, 1f).xxxx, (_e50.yyyy >= vec4(0f)));
    let _e70 = r1_;
    if ((((_e70.x < 0f) || (_e70.y < 0f)) || (_e70.z < 0f)) || (_e70.w < 0f)) {
        discard;
    }
    let _e90 = vPos;
    let _e92 = (vec4<f32>(-0f, -1f, 0.5f, 1f).zzzz + _e90.xxyw);
    r0_.y = _e92.y;
    r0_.z = _e92.z;
    let _e99 = r0_;
    let _e102 = c[3];
    let _e104 = (_e99 * _e102.xxyw);
    r0_.y = _e104.y;
    r0_.z = _e104.z;
    let _e111 = r0_;
    let _e112 = _e111.yzzw;
    let _e117 = textureSample(t1_, s1_, _e112.xy);
    r1_ = _e117;
    let _e120 = r0_;
    let _e124 = c[2];
    let _e127 = r1_;
    r0_.x = ((_e120.xxxx * _e124.xxxx) + -(_e127.xxxx)).x;
    let _e136 = r0_;
    let _e140 = c[3];
    r0_.x = (_e136.xxxx + -(_e140.zzzz)).x;
    let _e148 = r0_;
    r0_ = (_e148.xxxx + vec4<f32>(-0f, -1f, 0.5f, 1f).wwww);
    let _e159 = r0_;
    if ((((_e159.x < 0f) || (_e159.y < 0f)) || (_e159.z < 0f)) || (_e159.w < 0f)) {
        discard;
    }
    let _e173 = v0_;
    r0_.x = vec4((1f / _e173.yyyy.w)).x;
    let _e183 = r0_;
    let _e186 = v0_;
    r0_.x = (_e183.xxxx * _e186.xxxx).x;
    let _e193 = r0_;
    let _e200 = (_e193.xxxx * vec4<f32>(1f, 255f, 65025f, 0f));
    r0_.x = _e200.x;
    r0_.y = _e200.y;
    r0_.z = _e200.z;
    let _e209 = r0_;
    let _e210 = fract(_e209);
    r0_.x = _e210.x;
    r0_.y = _e210.y;
    r0_.z = _e210.z;
    let _e219 = r0_;
    let _e229 = r0_;
    let _e231 = ((_e219.yzzw * -(vec4<f32>(0.003921569f, 0f, 0f, 0f).xxyw)) + _e229);
    oC0_.x = _e231.x;
    oC0_.y = _e231.y;
    oC0_.z = _e231.z;
    let _e241 = c[1];
    oC0_.w = _e241.yyyy.w;
    let _e247 = oC0_;
    return Output(_e247);
}
