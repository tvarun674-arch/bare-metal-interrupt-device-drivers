class IRQ:
    def __init__(self): self.pending=set(); self.mask=set(); self.handlers={}
    def register(self,n,handler): self.handlers[n]=handler
    def raise_irq(self,n): self.pending.add(n)
    def dispatch(self):
        ready=self.pending-self.mask
        if not ready: return None
        n=min(ready)
        self.handlers[n]()
        self.pending.remove(n)
        return n
