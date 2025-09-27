#include <glpk.h>
#include <emscripten.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif


glp_smcp* EMSCRIPTEN_KEEPALIVE get_glp_smcp(int it_lim,  int msg_lev, int tm_lim) {
    glp_smcp *parm = malloc(sizeof *parm);
    glp_init_smcp(parm);
    parm->it_lim = it_lim;
    parm->msg_lev = msg_lev;
    parm->tm_lim = tm_lim;
    parm->presolve = 0; // disable presolver
    return parm;
}

int EMSCRIPTEN_KEEPALIVE solve_lp_itlim(glp_prob *P, glp_smcp *parm, int each) {
    parm->it_lim = parm->it_lim + each;
    return glp_simplex(P, parm);
}

int EMSCRIPTEN_KEEPALIVE solve_lp(glp_prob *P, int msg_lev, int tm_lim, int presolve) {
    glp_smcp parm;
    glp_init_smcp(&parm);
    parm.msg_lev = msg_lev;
    parm.tm_lim = tm_lim;
    parm.presolve = presolve;
    return glp_simplex(P, &parm);
}

int EMSCRIPTEN_KEEPALIVE solve_lp_exact(glp_prob *P, int msg_lev, int tm_lim, int it_lim) {
    glp_smcp parm;
    glp_init_smcp(&parm);
    parm.msg_lev = msg_lev;
    parm.tm_lim = tm_lim;
    parm.it_lim = it_lim;
    return glp_exact(P, &parm);
}

int EMSCRIPTEN_KEEPALIVE solve_mip(glp_prob *P, int msg_lev, int tm_lim, int presolve, double mip_gap) {
    glp_iocp parm;
    glp_init_iocp(&parm);
    parm.msg_lev = msg_lev;
    parm.tm_lim = tm_lim;
    parm.presolve = presolve;
    parm.mip_gap = mip_gap;
    return glp_intopt(P, &parm);
}

// Set primal/dual/pivot tolerances
void EMSCRIPTEN_KEEPALIVE set_glp_smcp_tols(glp_smcp *p,
    double tol_bnd, double tol_dj, double tol_piv) {
    p->tol_bnd = tol_bnd;  // primal feasibility tolerance (maps to legacy Eps)
    p->tol_dj  = tol_dj;   // dual feasibility tolerance
    p->tol_piv = tol_piv;  // pivot element tolerance
}

// Optional: presolve and method toggles
void EMSCRIPTEN_KEEPALIVE set_glp_smcp_presolve(glp_smcp *p, int on) {
    p->presolve = on ? GLP_ON : GLP_OFF;
}
void EMSCRIPTEN_KEEPALIVE set_glp_smcp_method(glp_smcp *p, int meth) {
    p->meth = meth;  // GLP_PRIMAL / GLP_DUAL / GLP_DUALP
}

// Solve with caller-configured control params
int EMSCRIPTEN_KEEPALIVE solve_lp_with_smcp(glp_prob *P, glp_smcp *p) {
    return glp_simplex(P, p);
}

// Free the control struct
void EMSCRIPTEN_KEEPALIVE free_glp_smcp(glp_smcp *p) { free(p); }

#ifdef __cplusplus
}
#endif
