__attribute__((export_name("step")))
void step(float *p, unsigned n, float dt) {
  for (unsigned i = 0; i < n; i++) {
    float *q = p + i * 4;
    float x = q[0];
    float y = q[1];
    float vx = q[2];
    float vy = q[3];
    x += vx * dt;
    y += vy * dt;
    if (x < 0.0f) x += 1.0f; else if (x > 1.0f) x -= 1.0f;
    if (y > 1.0f) { y -= 1.0f; vx *= 1.0001f; }
    if (vx > 0.9f) vx = -vx * 0.5f;
    q[0] = x;
    q[1] = y;
    q[2] = vx;
  }
}
