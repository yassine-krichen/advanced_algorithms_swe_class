Btree chercher(Btree t, int val)
{
    if(t==NULL)
    {
        return NULL;
    }
    for(int i=0;i<t->Nombre;i++)
    {
        if(t->Cle[i]==val)
        {
            return t;
        }
        else if(t->Cle[i]>val)
        {
            return chercher(t->Fils[i],val);
        }
    }
    return chercher(t->Fils[t->Nombre],val);
}

// use english only for the next functions