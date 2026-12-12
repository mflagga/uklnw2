import numpy as np
import matplotlib.pyplot as plt

Nxi=11

pot = np.loadtxt("pot.csv",delimiter=',')
pYa = np.loadtxt("pYa.csv",delimiter=',')
pY2a = np.loadtxt("pY2a.csv",delimiter=',')
pX0 = np.loadtxt("pX0.csv",delimiter=',')
pX9 = np.loadtxt("pX9.csv",delimiter=',')
pX50 = np.loadtxt("pX50.csv",delimiter=',')
pX90 = np.loadtxt("pX90.csv",delimiter=',')
EN = np.loadtxt("EN.csv",delimiter=',')
EL = np.loadtxt("EL.csv",delimiter=',')
EV = np.loadtxt("EV.csv",delimiter=',')
psi = np.loadtxt("psi.csv",delimiter=',')
psiV25 = np.loadtxt("psiV25.csv",delimiter=',')
psiV50 = np.loadtxt("psiV50.csv",delimiter=',')
psiV100 = np.loadtxt("psiV100.csv",delimiter=',')
psiV200 = np.loadtxt("psiV200.csv",delimiter=',')
psiV400 = np.loadtxt("psiV400.csv",delimiter=',')

# potencjal
pot = pot.reshape(-1,Nxi,Nxi,3)

plt.figure(figsize=(12,7))
for e in range(pot.shape[0]):
    plt.pcolormesh(pot[e,:,:,0],pot[e,:,:,1],pot[e,:,:,2],vmin=pot[:,:,:,2].min(),vmax=pot[:,:,:,2].max())
plt.colorbar(label=r"$\phi$ [mV]")
plt.gca().set_aspect('equal')
plt.xlabel("x [nm]")
plt.ylabel("y [nm]")
plt.title(r"Potencjał $\phi(x,y)$, V=100 mV")
plt.tight_layout()
plt.savefig("pot.png",dpi=150)
plt.close()

# przekroje y
plt.figure(figsize=(12,7))
plt.plot(pYa[:,0],pYa[:,1],label="Dół + a")
plt.plot(pY2a[:,0],pY2a[:,1],label="Dół + 2a")
plt.legend()
plt.xlabel("x [nm]")
plt.ylabel(r"$\phi$ [mV]")
plt.title("Przekroje poziome")
plt.grid(ls=":")
plt.tight_layout()
plt.savefig("pY.png",dpi=150)
plt.close()

# przekroje x
plt.figure(figsize=(12,7))
plt.plot(pX0[:,0],pX0[:,1],label="x=0 nm")
plt.plot(pX9[:,0],pX9[:,1],label="x=9 nm")
plt.plot(pX50[:,0],pX50[:,1],label="x=50 nm")
plt.plot(pX90[:,0],pX90[:,1],label="x=90 nm")
plt.legend()
plt.xlabel("y [nm]")
plt.ylabel(r"$\phi$ [mV]")
plt.title("Przekroje pionowe")
plt.grid(ls=":")
plt.tight_layout()
plt.savefig("pX.png",dpi=150)
plt.close()

# E od N
plt.figure(figsize=(12,7))
for k in range(EN.shape[1]-1):
    plt.plot(EN[:,0],EN[:,k+1],label=rf"$E_{{{k}}}$")
    plt.scatter(EN[:,0],EN[:,k+1])
plt.legend()
plt.xlabel("N")
plt.ylabel("E [meV]")
plt.grid(ls=":")
plt.tight_layout()
plt.savefig("EN.png",dpi=150)
plt.close()

# E od L
plt.figure(figsize=(12,7))
for k in range(EL.shape[1]-1):
    plt.plot(EL[:,0],EL[:,k+1],label=rf"$E_{{{k}}}$")
    plt.scatter(EL[:,0],EL[:,k+1])
plt.legend()
plt.xlabel("L [nm]")
plt.ylabel("E [meV]")
plt.grid(ls=":")
plt.tight_layout()
plt.savefig("EL.png",dpi=150)
plt.close()

# E od V
plt.figure(figsize=(12,7))
for k in range(EV.shape[1]-1):
    plt.plot(EV[:,0],EV[:,k+1],label=rf"$E_{{{k}}}$")
    plt.scatter(EV[:,0],EV[:,k+1])
plt.legend()
plt.xlabel("V [mV]")
plt.ylabel("E [meV]")
plt.grid(ls=":")
plt.tight_layout()
plt.savefig("EV.png",dpi=150)
plt.close()

# f falowe
psi = psi.reshape(-1,Nxi,Nxi,6)

for k in range(4):
    vmax = np.abs(psi[:,:,:,k+2]).max()
    plt.figure(figsize=(12,7))
    for e in range(psi.shape[0]):
        plt.pcolormesh(psi[e,:,:,0],psi[e,:,:,1],psi[e,:,:,k+2],cmap='seismic',vmin=-vmax,vmax=vmax)
    plt.colorbar(label=r"$\psi$ [nm$^{-1}$]")
    plt.gca().set_aspect('equal')
    plt.xlabel("x [nm]")
    plt.ylabel("y [nm]")
    plt.title(rf"$\psi_{k}$, E={EN[-1,k+1]:.3f} meV")
    plt.tight_layout()
    plt.savefig(f"psi{k}.png",dpi=150)
    plt.close()

# petla po V
psiVall = [psiV25,psiV50,psiV100,psiV200,psiV400]
for i in range(5):
    V = int(EV[i,0])
    psiV = psiVall[i].reshape(-1,Nxi,Nxi,6)
    for k in range(4):
        vmax = np.abs(psiV[:,:,:,k+2]).max()
        plt.figure(figsize=(12,7))
        for e in range(psiV.shape[0]):
            plt.pcolormesh(psiV[e,:,:,0],psiV[e,:,:,1],psiV[e,:,:,k+2],cmap='seismic',vmin=-vmax,vmax=vmax)
        plt.colorbar(label=r"$\psi$ [nm$^{-1}$]")
        plt.gca().set_aspect('equal')
        plt.xlabel("x [nm]")
        plt.ylabel("y [nm]")
        plt.title(rf"V={V} mV, $\psi_{k}$, E={EV[i,k+1]:.3f} meV")
        plt.tight_layout()
        plt.savefig(f"psiV{V}_{k}.png",dpi=150)
        plt.close()
